"""The game's movies: the disc's 20 Bink files (vcMovie/*.bik) as MPEG-1 video with MP2 sound, assets/movies/.

    py -3 tools/assets/movies.py              writes assets/movies/<name>.mpg, the name in lower case
    py -3 tools/assets/movies.py --check      each movie written against its Bink: its size, its frames and
                                              their time, its sound
    py -3 tools/assets/movies.py intro m104   only those

RAD's Bink is out of the port (PENDING.md, decision 7): the port plays its movies through an interface of
its own (src/movie/movie.h) with a backend that decodes a free format, MPEG-1 with MP2 sound in an MPEG
program stream through pl_mpeg (src/movie/movie_mpeg1.c). This turns the disc's movies into that format
as the assets are extracted, with FFmpeg's decoder of Bink (FFmpeg on the PATH, or FFMPEG naming it):
it reads them here and never goes into the executable. ROBOTECH_MOVIES_DIR tells the game where they are
(src/bink_bridge.c; assets/movies from the folder it runs in by default).

What changes from the disc. The picture is encoded again, so it is not the Bink's bit for bit: at the
default quality (-q:v 3) a movie keeps an SSIM of 0.987-0.990 against its Bink, 45-47 dB (FFmpeg's ssim and
psnr; build/tanda-1216/m-bink/report.md has the comparison of the formats). MPEG-1 takes only its own frame
rates: the Bink's 29.97 (2997/100, and TDK Logo's 500000/16683) become 30000/1001, the same to 0.01%;
robo-legal's 4 a second, which MPEG-1 does not have, becomes 24 with each frame shown six times, so the
game counts 24 frames where it counted 4 and the movie lasts as long. The sound, Bink's own codec at 44.1
or 48 kHz, becomes MP2 at 224 kbit/s at the same rate, always in two channels.
"""
import concurrent.futures, json, os, shutil, subprocess, sys, time
from fractions import Fraction

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import vc2

MOVIES = os.path.join(vc2.RESOURCES, "vcMovie")
OUT = os.path.join(vc2.ASSETS, "movies")
QUALITY = "3"                       # mpeg1video's -q:v: 2 is the finest, 31 the coarsest
SOUND_BITRATE = "224k"
# MPEG-1's frame rates (its picture_rate codes 1 to 8)
MPEG1_RATES = [Fraction(24000, 1001), Fraction(24), Fraction(25), Fraction(30000, 1001), Fraction(30),
               Fraction(50), Fraction(60000, 1001), Fraction(60)]
THREADS = 8                         # movies converted at once; each encode is one thread of FFmpeg's


def tool(name):
    """FFmpeg's ffmpeg or ffprobe: FFMPEG names ffmpeg, the other is beside it; else the PATH's."""
    given = os.environ.get("FFMPEG")
    if given:
        path = given if name == "ffmpeg" else os.path.join(os.path.dirname(given), name + os.path.splitext(given)[1])
        if os.path.isfile(path):
            return path
    path = shutil.which(name)
    if not path:
        sys.exit("%s not found: put FFmpeg on the PATH or name its ffmpeg in FFMPEG" % name)
    return path


def probe(path):
    """The movie's streams as ffprobe says, with its frames counted."""
    result = subprocess.run([tool("ffprobe"), "-v", "error", "-count_frames", "-show_streams", "-of", "json", path],
                            capture_output=True, text=True, encoding="utf-8", errors="replace")
    if result.returncode:
        raise RuntimeError("ffprobe %s: %s" % (path, result.stderr.strip()[-300:]))
    streams = json.loads(result.stdout)["streams"]
    video = next(s for s in streams if s["codec_type"] == "video")
    audio = next((s for s in streams if s["codec_type"] == "audio"), None)
    return {"width": video["width"], "height": video["height"],
            "frames": int(video.get("nb_read_frames") or video.get("nb_frames") or 0),
            # the stream's own rate: r_frame_rate is ffprobe's guess, twice it where there are B-frames
            "rate": Fraction(video["avg_frame_rate"] if video.get("avg_frame_rate", "0/0") != "0/0"
                             else video["r_frame_rate"]),
            "sound": int(audio["sample_rate"]) if audio else 0}


def mpeg1_rate(rate):
    """MPEG-1's rate for a movie's: the nearest, where it is within 0.1% (30 stays 30, 29.97 is 30000/1001),
    else the first that repeats each frame a whole number of times (4 a second: 24), else 30000/1001. And how
    many times each frame is shown."""
    nearest = min(MPEG1_RATES, key=lambda r: abs(r - rate))
    if abs(nearest - rate) <= rate / 1000:
        return nearest, 1
    for r in MPEG1_RATES:
        if (r / rate).denominator == 1:
            return r, int(r / rate)
    return Fraction(30000, 1001), 1


def name_of(path):
    return os.path.splitext(os.path.basename(path))[0].lower()


def convert(path):
    """One movie: assets/movies/<name>.mpg, and what was done as a line."""
    start = time.time()
    source = probe(path)
    rate, repeat = mpeg1_rate(source["rate"])
    out = os.path.join(OUT, name_of(path) + ".mpg")
    args = [tool("ffmpeg"), "-hide_banner", "-nostdin", "-y", "-v", "error", "-i", path]
    if repeat > 1:
        # each frame shown `repeat` times, the last one too
        args += ["-vf", "fps=%d/%d" % (rate.numerator, rate.denominator)]
    args += ["-r", "%d/%d" % (rate.numerator, rate.denominator),
             "-c:v", "mpeg1video", "-q:v", QUALITY, "-bf", "2", "-g", "15", "-threads", "1"]
    if source["sound"]:
        args += ["-c:a", "mp2", "-b:a", SOUND_BITRATE, "-ac", "2", "-ar", str(source["sound"])]
    else:
        args += ["-an"]
    args += ["-f", "mpeg", out + ".part"]
    result = subprocess.run(args, capture_output=True, text=True, encoding="utf-8", errors="replace")
    if result.returncode:
        raise RuntimeError("ffmpeg %s: %s" % (path, result.stderr.strip()[-400:]))
    os.replace(out + ".part", out)
    return "%-20s %dx%d, %d frames at %s -> %s a second, sound %s, %.1f MB, %.0f s" % (
        name_of(path), source["width"], source["height"], source["frames"], source["rate"], rate,
        "%d Hz" % source["sound"] if source["sound"] else "none", os.path.getsize(out) / 1e6, time.time() - start)


def check(path):
    """One movie written against its Bink: (whether it holds, the line)."""
    out = os.path.join(OUT, name_of(path) + ".mpg")
    if not os.path.isfile(out):
        return False, "%-20s not written" % name_of(path)
    source, written = probe(path), probe(out)
    rate, repeat = mpeg1_rate(source["rate"])
    problems = []
    if (written["width"], written["height"]) != (source["width"], source["height"]):
        problems.append("size %dx%d, the Bink's %dx%d" % (written["width"], written["height"], source["width"],
                                                         source["height"]))
    if written["frames"] != source["frames"] * repeat:
        problems.append("%d frames, the Bink's %d%s" % (written["frames"], source["frames"],
                                                        " times %d" % repeat if repeat > 1 else ""))
    if written["rate"] != rate:
        problems.append("%s a second, not %s" % (written["rate"], rate))
    if written["sound"] != source["sound"]:
        problems.append("sound at %d Hz, the Bink's %d" % (written["sound"], source["sound"]))
    line = "%-20s %s" % (name_of(path), "; ".join(problems) or "%d frames at %s, sound %s" % (
        written["frames"], rate, "%d Hz" % written["sound"] if written["sound"] else "none"))
    return not problems, line


def main():
    args = sys.argv[1:]
    checking = "--check" in args
    names = [a.lower() for a in args if not a.startswith("--")]
    paths = sorted(p for p in (os.path.join(MOVIES, f) for f in os.listdir(MOVIES)) if p.lower().endswith(".bik"))
    if names:
        paths = [p for p in paths if name_of(p) in names]
    if not paths:
        sys.exit("no movie in %s" % MOVIES)
    os.makedirs(OUT, exist_ok=True)
    start = time.time()
    with concurrent.futures.ThreadPoolExecutor(THREADS) as pool:
        # the results in the movies' order, whichever ends first
        results = list(pool.map(check if checking else convert, paths))
    ok = True
    for result in results:
        if checking:
            ok &= result[0]
            result = result[1]
        print("  " + result, flush=True)
    print("  %d movies, %.0f s" % (len(paths), time.time() - start))
    if checking:
        print("check: " + ("every movie as its Bink" if ok else "DIFFERENCES"))
    sys.exit(0 if ok else 1)


if __name__ == "__main__":
    main()
