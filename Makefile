# Configurazione
FQBN = esp32:esp32:esp32
PORT = /dev/ttyUSB0
BAUD = 115200
SKETCH = .

# Comandi
compile:
	arduino-cli compile --fqbn $(FQBN) $(SKETCH)

upload:
	arduino-cli upload -p $(PORT) --fqbn $(FQBN) $(SKETCH)

monitor:
	arduino-cli monitor -p $(PORT) -c baudrate=$(BAUD)

# Combo (tipo "run")
run: compile upload monitor
cu: compile upload
# Pulizia
clean:
	rm -rf build
