
2. Your 8-Bit Read Loop (Spots-on!)

Once SDA is released by the Master, your exact loop repeats 8 times (MSB first):
• Stage 1: Pull the SCL line LOW, and add a short delay. (During this LOW period, the Slave places the next data bit onto the SDA line).
• Stage 2: Let go of the SCL line so it goes HIGH, and add a short delay (so the signal stabilizes).
• Stage 3: Read the SDA line while SCL is HIGH, and shift that bit into your byte variable.

3. The 9th Clock Cycle: Master Sends ACK or NACK

After your loop finishes reading the 8th bit (while SCL is still HIGH), the roles reverse for the 9th clock pulse—now the Master has to tell the Slave whether it wants more data or wants to stop:
• Stage 1: Pull the SCL line LOW (and add a short delay).
• Stage 2: Master drives SDA:
	• To keep reading more bytes (ACK): Master pulls SDA LOW.
	• To stop reading after this byte (NACK): Master releases SDA (lets it float HIGH).
• Stage 3: Let go of the SCL line so it goes HIGH, and add a short delay (the Slave reads the Master's ACK/NACK now).
• Stage 4: Pull the SCL line LOW (and if you sent an ACK, release SDA right after so the Slave can send the next byte).
(Note: On the very last byte you want to read, you must send a NACK so the Slave knows to let go of the SDA line; otherwise, the Slave might hold SDA LOW for the next bit and block you from sending a STOP condition!)

Pull The SCL LOW
Wait for the Line to Settle
Put the ACK/NACK on the Line
Let the SCL go HIGH
Delay
If NACK:
  STOP:
    Pull the SCL LOW
    Pull the SDA LOW
    Delay
    Let the SCL go HIGH
    Delay
    Let the SDA go HIGH
If ACK:
  START REPEATED:(This for the next entire transmission, You just need to the do the data receive loop again for general second data receive. The repeated start is generally used after a write to the to the Peripheral, When the master need to change the direction).
    Pull the SCL LOW
    Let the SDA go HIGH
    Let the SCL go HIGH
    Pull the SDA LOW
