
---
title: Team Block Diagram
---

## Team Block Diagram, Process Diagram, and Message Structure
[Team_Block_Diagram](https://app.diagrams.net/#G1Mv4OLmAqWyhrVXr4TWVB89evNlQIgr9X#%7B%22pageId%22%3A%22DuODgdJueQHADXTg6JkB%22%7D)
![Block_Diagram_Image](image/team_diagram2.png)

The three boards of our block diagram consist of Joseph's Inertial Measurement and Display Board, Caden's Distance Sensor Board, and Emma's Motor Actuation Board. Since Joseph's board outputs a motor direction based on the comparison between his own board's direction and Caden's output direction, there was, originally, a simple daisy chain connection between the three boards. But, after considering the failure of Joseph's board, another connection between Caden and Emma's board was made to ensure the motor would receive directional data even if a board failed.

## Changes to the Block Diagram

Since the original submission, the block diagram was updated to match the final design:

* **Redundant connection added:** A direct connection from Caden's board to Emma's board was added alongside the original daisy chain, so the actuation board still receives directional data if Joseph's board fails.
* **Actuator replaced with an LED system:** The linear actuator on Emma's board was replaced with two LEDs driven by the FAN8100N H-bridge. One LED lights for each direction, showing the forward and reverse commands the actuator would receive. This change was made because the 12 V actuators we considered need more voltage and current than the FAN8100N can supply.
* **Simplified communication between boards:** The boards now send direction commands over two plain digital lines (CW and CCW) instead of serial messages, which made the system easier to test and debug.
* **Pin assignments updated:** The connector pins on each board were updated to match the final PCBs and code.