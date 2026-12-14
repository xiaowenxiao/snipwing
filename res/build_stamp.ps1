$ErrorActionPreference = 'Stop'
$zone = [TimeZoneInfo]::FindSystemTimeZoneById('China Standard Time')
$time = [TimeZoneInfo]::ConvertTime([DateTimeOffset]::UtcNow, $zone)
$culture = [Globalization.CultureInfo]::InvariantCulture
$day = $time.ToString('yy.MMdd', $culture)
$seconds = $time.Hour * 3600 + $time.Minute * 60 + $time.Second
$version = $day + '.' + $seconds.ToString('D5', $culture)
$date = $time.ToString('yyyy-MM-dd', $culture)

# Windows stores four unsigned 16-bit numbers. Split the time into HHmm and ss.
$fixedVersion = '{0},{1},{2},{3}' -f ($time.Year % 100), ($time.Month * 100 + $time.Day), `
    ($time.Hour * 100 + $time.Minute), $time.Second
@(
    ('#define SNIPWING_VERSION L"{0}"' -f $version)
    ('#define SNIPWING_VERSION_TEXT "{0}"' -f $version)
    ('#define SNIPWING_VERSION_FIXED {0}' -f $fixedVersion)
    ('#define SNIPWING_RELEASE_DATE L"{0}"' -f $date)
    ('#define SNIPWING_BUILD_DETAILS "Release date: {0} (UTC+08:00)"' -f $date)
) | Set-Content -Encoding ASCII -LiteralPath 'build/build_stamp.h'
