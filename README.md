# Chaldini-Plate-Simulation
This was my final project for PH 385, I replicated how Chaldini plates work with 5 different shapes and the ability to change the frequency of the sound to see how the patterns change at different frequencies.

# Chladni Plate Simulation: Controls

## Frequency

| Input | Action |
|---|---|
| **Mouse drag** on the slider | Set the frequency (1 to 2500 Hz) |
| **Up / Down arrow** | +1 Hz / −1 Hz |
| **Right / Left arrow** | +10 Hz / −10 Hz |
| **Enter** | Start typing an exact frequency |

### While typing a frequency

- Type digits and a decimal point
- **Enter** confirms, **Backspace** deletes a character, **Esc** cancels
- The slider and other shortcuts are disabled until you confirm or cancel

## Plate shape

| Key | Shape |
|---|---|
| **S** | Square |
| **C** | Circle |
| **T** | Triangle |
| **P** | Pentagon |
| **H** | Hexagon |

## Data and recording

| Key | Action |
|---|---|
| **L** | Log the current time, frequency, and shape to `simulation_log.csv` |
| **E** | Export the plate grid to `plate_data.csv` |
| **G** | Start or stop recording frames for a GIF (saved to `frames/`) |

## Notes

- Changing the frequency or the shape resets the on-screen timer.
- **Esc** only cancels typing; close the window to quit.
- Starting a new recording with **G** clears the previous frames.
<br>
Due to the fact that I cannot upload a gif larger than 10 MB, I have screen shot of how the simulation runs: <br>
Square Plate<br>
<img width="703" height="832" alt="Screenshot 2026-12-07 at 2 52 08 PM" src="https://github.com/user-attachments/assets/99ae4eeb-c25e-4fc9-8727-c6fd951ff009" />
<br>
Triangle Plate<br>
<img width="701" height="830" alt="Screenshot 2026-12-07 at 2 52 42 PM" src="https://github.com/user-attachments/assets/08dbb55c-9c9f-42a1-8bce-1fd4940956d1" />
<br>
Circle<br>
<img width="702" height="833" alt="Screenshot 2026-12-07 at 2 53 19 PM" src="https://github.com/user-attachments/assets/376e85e5-da83-4a02-93ee-d88bec476fd9" />
<br>
Hexagon Plate<br>
<img width="701" height="832" alt="Screenshot 2026-12-07 at 2 54 03 PM" src="https://github.com/user-attachments/assets/8c3bcd15-8989-439e-af0c-4314619f9063" />
<br>
Pentagon plate<br>
<img width="703" height="833" alt="Screenshot 2026-12-07 at 2 55 20 PM" src="https://github.com/user-attachments/assets/5ebdad3c-dfa9-4a2a-9098-7c392dbff9d6" />
