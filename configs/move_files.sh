#!/sbin/sh
#
# Promote the firmware variant that matches this board.
#
# TB-8703F is an APQ8053 (baseband "apq"), TB-8703X and TB-8703N are
# MSM8953 (baseband "msm"). The Adreno zap shader is signed for its SoC,
# so the two sets cannot be swapped and only one may end up in
# /vendor/firmware/.

baseband="$(getprop ro.boot.baseband 2>/dev/null)"

if [ -z "$baseband" ]; then
    for arg in $(cat /proc/cmdline); do
        case "$arg" in
            androidboot.baseband=*) baseband="${arg#*=}" ;;
        esac
    done
fi

case "$baseband" in
    apq|msm) ;;
    *)
        # Leave variant/ untouched rather than delete it: an unknown
        # baseband is not a reason to strip the firmware from both boards.
        echo "move_files: unknown baseband '$baseband', keeping variant/"
        exit 0
        ;;
esac

src="/vendor/firmware/variant/$baseband"

if [ ! -d "$src" ]; then
    echo "move_files: $src not found"
    exit 0
fi

mv "$src"/* /vendor/firmware/ || exit 1
rm -rf /vendor/firmware/variant
