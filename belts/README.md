# Belts

Each belt is an elastic band with 30 AWG wire stitched along it in a sinusoidal pattern. The wire forms a loop around the body, and its inductance changes as the chest or abdomen expands.

- **Thoracic (top) belt:** carries the enclosure and connects to J1 through metal snap fasteners.
- **Abdominal (bottom) belt:** closes with a metal clasp and connects to J2 through a separate lead.

## Materials

- Elastic band (I used 40mm)
- 30 AWG tinned copper wire, silicone-insulated (~1.2 m per belt)
- Needle and thread
- 2 metal sew-on press snaps, 12 mm diameter (thoracic belt). Both halves are used: the female half goes on the belt and the male half on the enclosure.
- 1 metal clasp (abdominal belt)
- 2 printed belt connectors: [`Connector_left.stl` and `Connector_right.stl`](../enclosure/)
- PicoBlade-compatible cable and heat-shrink tubing (abdominal lead)
- Hot glue (Can use more professional method for mounting the snaps, this one just worked for me)

## Thoracic belt

1. **Print the two belt connectors.** They hold the snaps and act as strain relief for the wire.
2. **Sew one connector to each end of the belt.** Loop the band around the connector's bar and stitch it down.

   <img src="../docs/images/belt_connector.jpeg" alt="Belt connector sewn to the end of the elastic band" width="350">

3. **Stitch the wire along the belt in a sinusoid,** tacking it down at every peak and at every point where it crosses the middle of the belt. This takes about an hour per belt.

   <img src="../docs/images/wire_sinusoidal.jpeg" alt="Wire stitched in a sinusoidal pattern along two belts" width="450">

4. **Solder each wire end to a female snap,** then glue the snap into its connector. The male snaps on the enclosure close the loop through J1.

   <img src="../docs/images/wire_connector.jpeg" alt="Wire end attached at the end of the belt" width="450">

## Abdominal belt

1. **Stitch the wire** the same way as on the thoracic belt.
2. **Attach the belt ends to the metal clasp.**
3. **Make the lead to J2.** Twist two wires together, cover them with heat-shrink tubing, and fit a PicoBlade-compatible plug on one end. Connect the other end to the two belt wire ends.

   <img src="../docs/images/metal_clasp.jpeg" alt="Abdominal belt with clasp and lead" width="450">

Keep the lead short and fix it to the body with tape when running the measurements. It is electrically part of the LC tank, so any movement of the lead shows up in the signal (see [Limitations](../README.md#limitations)).

## Check

Measure continuity between each belt's two terminals with a multimeter before connecting the belts to the board.