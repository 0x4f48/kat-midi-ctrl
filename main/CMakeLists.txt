idf_component_register(SRCS "led.c" "battery-monitor.c" "main.c" "wifi-ota.c" "midi.c" "battery-monitor.c"
	INCLUDE_DIRS "."
	EMBED_TXTFILES web/index.html
)
