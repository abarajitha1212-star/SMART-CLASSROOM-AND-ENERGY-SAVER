# Smart Classroom Energy Saver

**Automatic occupancy detection and fan control using Arduino and PIR sensors**

Team: **Five Stars**  
Institution: **KPR Institute of Engineering and Technology**  
Theme: **Smart Building and Sustainable Development**

## Project overview

This prototype uses two PIR motion sensors to detect movement in a classroom. An Arduino Uno reads the sensors, applies an absence timeout, controls a relay module, and displays the classroom status on a 16x2 LCD.

- Motion from either PIR sensor marks the room as **OCCUPIED**.
- The relay is activated and the fan is switched ON.
- When no motion is detected for the configured timeout, the room becomes **EMPTY** and the fan is switched OFF.
- The LCD displays `CLASSROOM` and either `OCCUPIED` or `EMPTY`.

A PIR sensor detects **movement**, not continuous human presence. The timeout helps avoid switching the fan off immediately when someone is sitting still.

## Repository contents

```text
Smart-Classroom-Energy-Saver/
├── README.md
├── code/
│   └── SmartClassroomEnergySaver.ino
├── docs/
│   ├── Project_Report.pdf
│   └── Project_Presentation.pptx
└── media/
    ├── Prototype_Photo.jpg
    └── Prototype_Demonstration.mp4
```

## Hardware used

- Arduino Uno
- 2 PIR motion sensors
- 2-channel relay module (channel 1 used)
- 16x2 LCD (I2C or parallel)
- Prototype fan / suitable fan load
- Breadboard, jumper wires, USB cable and suitable power supply

## Pin configuration in the sample sketch

| Component signal | Arduino Uno |
|---|---:|
| PIR 1 OUT | D2 |
| PIR 2 OUT | D3 |
| Relay IN1 | D8 |
| I2C LCD SDA | A4 |
| I2C LCD SCL | A5 |
| Low-voltage VCC | 5V, only if supported by the module |
| Low-voltage GND | GND |

For a parallel LCD, the sketch uses RS=D12, E=D11, D4=D10, D5=D9, D6=D6 and D7=D5.

**Check the labels and datasheets of your actual modules before wiring.** Module pinouts and electrical requirements can vary.

## Arduino IDE setup

1. Install and open the Arduino IDE.
2. Open `code/SmartClassroomEnergySaver.ino`.
3. Select **Tools → Board → Arduino AVR Boards → Arduino Uno** (or the matching board).
4. Connect the Arduino using a USB data cable.
5. Select the correct port under **Tools → Port**.
6. If using an I2C LCD, install a compatible `LiquidCrystal_I2C` library through Library Manager. `Wire` is included with the Arduino environment.
7. Check the configuration at the top of the sketch:
   - `USE_I2C_LCD`: `1` for I2C or `0` for a parallel LCD.
   - `RELAY_ACTIVE_LOW`: `1` for active-LOW or `0` for active-HIGH. Verify your relay.
   - `LCD_I2C_ADDRESS`: set to the address found by scanning your LCD (often `0x27` or `0x3F`).
8. Click **Verify**, then **Upload**.
9. Allow the PIR sensors to warm up. The sample sketch uses 60 seconds.
10. Test the sensors, LCD and relay separately using a safe low-voltage test load before integrating the complete prototype.

The demonstration absence timeout is 30 seconds. For a real classroom, choose a longer timeout after testing and observing the room.

## Safety

**Do not connect or handle mains-powered fan wiring as part of an unsupervised student activity.** Mains wiring can cause fatal electric shock or fire. A qualified electrician must complete the fan power circuit using correctly rated components, insulation, earthing and suitable protection in an enclosed housing. The Arduino is not connected directly to the fan supply. Test the low-voltage control side first with a safe low-voltage load.

## Testing checklist

- [ ] PIR sensor 1 detects movement.
- [ ] PIR sensor 2 detects movement.
- [ ] LCD displays the startup and room-status messages.
- [ ] Relay behavior and active level are verified with a safe low-voltage load.
- [ ] Movement changes the status to OCCUPIED.
- [ ] No movement for the full timeout changes the status to EMPTY.
- [ ] Power cycling starts with the fan relay OFF.
- [ ] Actual test observations are recorded in the report.

No measured energy savings are claimed in this repository. Add results only after carrying out and recording real tests.

## Collaborating with your friend on GitHub

### 1. Create the repository

1. Sign in to GitHub.
2. Click the **+** icon at the top-right and choose **New repository**.
3. Name it `Smart-Classroom-Energy-Saver`.
4. Add a short description, such as `Arduino-based classroom occupancy detection and fan control`.
5. Choose **Public** if you want anyone to view it, or **Private** if only invited people should see it.
6. Do not select options to add a README, `.gitignore` or license because this ZIP already contains project files.
7. Click **Create repository**.

### 2. Upload this ZIP's contents

1. Download and extract `Smart-Classroom-Energy-Saver.zip` on your computer.
2. Open the extracted `Smart-Classroom-Energy-Saver` folder.
3. In your new GitHub repository, choose **Add file → Upload files**.
4. Drag the contents of the extracted folder (the `README.md`, `code`, `docs` and `media` items) into the upload area. Upload the folder contents, not the ZIP file itself.
5. Wait for the uploads to finish.
6. Enter a commit message such as `Add project code, report, presentation and prototype media`.
7. Click **Commit changes**.

### 3. Invite your friend as a collaborator

1. Open the repository on GitHub.
2. Go to **Settings**.
3. In the left sidebar, open **Collaborators** (sometimes shown under **Access**).
4. Click **Add people**.
5. Search for your friend's exact GitHub username or email.
6. Select the correct account and send the invitation.
7. Your friend must accept the invitation before they can collaborate.

Only give repository access to people you trust. For a private repository, your friend needs to accept the invitation to view and contribute.

### 4. How both of you can work safely

- Agree who is editing which file before making changes.
- Your friend should open an issue or tell you what they plan to change.
- For substantial changes, each person can create a separate branch and open a Pull Request.
- Review the changes before merging them into the main branch.
- Avoid both editing and uploading different versions of the same file at the same time.

## Team

- B Keerthii
- Adhithya Prabhu H
- Sri Angala Parameshwari
- K R Abarajitha
- Sabum Milto Mbah

Faculty mentor: Ms. M.A Asuvanthi

---

This repository packages the supplied project report, presentation, prototype photo and demonstration video, along with the Arduino sketch documented in the report. Verify all settings against the physical components before uploading the sketch.
