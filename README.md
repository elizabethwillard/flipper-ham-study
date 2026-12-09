# Ham Study

An offline study guide and quick reference for the US amateur radio (ham) license exam, right on your Flipper Zero.

Instead of drilling the question pool, Ham Study gives you short, readable explanations of the ideas behind it, organized by topic so you can review anywhere.

## Topics

- **FCC Rules**: license classes, identifying, control operators, power limits
- **Operating**: phonetic alphabet, Q-codes, repeaters, simplex, emergencies
- **Electronics**: Ohm's law, power, metric prefixes, components
- **Antennas**: wavelength, dipole and vertical lengths, SWR, feed lines
- **Propagation**: line of sight, the ionosphere, sporadic E, ducting
- **Bands (Tech)**: Technician frequency privileges
- **Safety**: RF exposure, electrical and tower safety

## Usage

- Open **Apps > Tools > Ham Study**.
- Pick a category, then a topic.
- Use **Up/Down** to scroll and **Back** to go back.

Content is a study aid only. Always check current FCC Part 97 rules.

## Building

This app builds with [uFBT](https://pypi.org/project/ufbt/):

```
uv tool install ufbt
ufbt update
ufbt            # build
ufbt launch     # build, install and run on a connected Flipper
```

## License

MIT
