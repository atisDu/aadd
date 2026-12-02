/* See LICENSE file for copyright and license details. */

/* Rendered by aadd: @AADD_*@ values come from ~/.config/aadd/aadd.conf */
#define AADD_LAPTOP @AADD_LAPTOP@

/* interval between updates (in ms) */
const unsigned int interval = 1000;

/* text to show if no value can be retrieved */
static const char unknown_str[] = "n/a";

/* maximum output string length */
#define MAXLEN 2048

/*
 * function            description                     argument (example)
 *
 * battery_perc        battery percentage              battery name (BAT0)
 *                                                     NULL on OpenBSD/FreeBSD
 * battery_state       battery charging state          battery name (BAT0)
 *                                                     NULL on OpenBSD/FreeBSD
 * battery_remaining   battery remaining HH:MM         battery name (BAT0)
 *                                                     NULL on OpenBSD/FreeBSD
 * cpu_perc            cpu usage in percent            NULL
 * cpu_freq            cpu frequency in MHz            NULL
 * datetime            date and time                   format string (%F %T)
 * disk_free           free disk space in GB           mountpoint path (/)
 * disk_perc           disk usage in percent           mountpoint path (/)
 * disk_total          total disk space in GB          mountpoint path (/)
 * disk_used           used disk space in GB           mountpoint path (/)
 * entropy             available entropy               NULL
 * gid                 GID of current user             NULL
 * hostname            hostname                        NULL
 * ipv4                IPv4 address                    interface name (eth0)
 * ipv6                IPv6 address                    interface name (eth0)
 * kernel_release      `uname -r`                      NULL
 * keyboard_indicators caps/num lock indicators        format string (c?n?)
 *                                                     see keyboard_indicators.c
 * keymap              layout (variant) of current     NULL
 *                     keymap
 * load_avg            load average                    NULL
 * netspeed_rx         receive network speed           interface name (wlan0)
 * netspeed_tx         transfer network speed          interface name (wlan0)
 * num_files           number of files in a directory  path
 *                                                     (/home/foo/Inbox/cur)
 * ram_free            free memory in GB               NULL
 * ram_perc            memory usage in percent         NULL
 * ram_total           total memory size in GB         NULL
 * ram_used            used memory in GB               NULL
 * run_command         custom shell command            command (echo foo)
 * separator           string to echo                  NULL
 * swap_free           free swap in GB                 NULL
 * swap_perc           swap usage in percent           NULL
 * swap_total          total swap size in GB           NULL
 * swap_used           used swap in GB                 NULL
 * temp                temperature in degree celsius   sensor file
 *                                                     (/sys/class/thermal/...)
 *                                                     NULL on OpenBSD
 *                                                     thermal zone on FreeBSD
 *                                                     (tz0, tz1, etc.)
 * uid                 UID of current user             NULL
 * uptime              system uptime                   NULL
 * username            username of current user        NULL
 * vol_perc            OSS/ALSA volume in percent      mixer file (/dev/mixer)
 *                                                     NULL on OpenBSD
 * wifi_perc           WiFi signal in percent          interface name (wlan0)
 * wifi_essid          WiFi ESSID                      interface name (wlan0)
 */



/* power profile as a Nerd Font icon: rocket / scales / leaf */
static const char powerprofile[] = "case \"$(powerprofilesctl get 2>/dev/null)\" in \
                                    balanced) printf '󰗑';; performance) printf '󰑣';; power-saver) printf '󰌪';; esac";

/* icon for the default-route interface: wifi / ethernet / disconnected */
static const char network[]     = "i=$(awk '$2 == \"00000000\" {print $1; exit}' /proc/net/route); \
                                   if [ -z \"$i\" ]; then printf '󰖪'; elif [ -d /sys/class/net/$i/wireless ]; then printf '󰖩'; else printf '󰈀'; fi";

/* Nerd Font battery icon filled to the nearest 10% (charging set while charging),
 * then capacity: the list holds 0%..100%, so shift away the levels below */
static const char battery[]     = "b=$(ls -d /sys/class/power_supply/BAT* 2>/dev/null | head -n1); c=$(cat $b/capacity); \
                                   if [ \"$(cat $b/status)\" = Charging ]; then set -- 󰢟 󰢜 󰂆 󰂇 󰂈 󰢝 󰂉 󰢞 󰂊 󰂋 󰂅; \
                                   else set -- 󰂎 󰁺 󰁻 󰁼 󰁽 󰁾 󰁿 󰂀 󰂁 󰂂 󰁹; fi; \
                                   shift $(( (c + 5) / 10 )); printf '%s %s%%' \"$1\" \"$c\"";

/* draw in watts and hours left (to empty, or to full while charging); hidden at 0 W */
static const char batpower[]    = "b=$(ls -d /sys/class/power_supply/BAT* 2>/dev/null | head -n1); \
                                   awk -v s=\"$(cat $b/status)\" '{v[FILENAME]=$1} END { p=v[ARGV[1]]; if (p <= 0) exit; \
                                   e = s == \"Charging\" ? v[ARGV[3]] - v[ARGV[2]] : v[ARGV[2]]; printf \"%.1fW/%.1fh\", p/1e6, e/p }' \
                                   $b/power_now $b/energy_now $b/energy_full";

static const struct arg args[] = {
	/* function format          argument */
  /* icons: Nerd Font glyphs (FantasqueSansM Nerd Font Propo is the bars' fallback font) */
  { cpu_perc,     "  %s%%  ", NULL         },
  { ram_perc,     " %s%%  ", NULL         },
  { run_command,  "%s  ",          network      },
#if AADD_LAPTOP
  { run_command,  "%s  ",          powerprofile },
  { run_command,  "%s  ",          battery      },
  { run_command,  "%s ",           batpower     },
#endif
};
