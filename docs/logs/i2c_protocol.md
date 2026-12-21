# Understanding the I2C Protocol via Bit Banging
The I2C Protocol is very effective for low speed requirements and transfer mainly due to the wire requirements, There are only two wires which need to be controlled which are the SDA (Serial Data) and SCL (Serial Clock)
There are mainly three stages to a I2C Transmitter and Receiver
- The Start Condition
- The Data
- The R/W
- The ACK and NACK
- The Repeated Start, If required
- The Stop Condition
There are mainly two entities between which data transfer can happen
- The Master
- The Slave

The Master always controls the SCL, except when there is a case of Clock Stretching when the data is not ready from the Slave side.
There are several case which this protocol can be designed to receiver or send data
- Master Transmitter(Slave Receiver)
- Master Receiver(Slave Transmitter)

## The State of the SDA and SCL Pins
- The SDA and the SCL pins have to be configured as Open Drain with 1K Pull Up Resistors. 
- The line is normally held high and dragged down when required by the Master or the Slave
- The terms pull the line low or dragging the line low means the The line is now set at a zero state or LOW
- The terms let go of the line means, The master of slave lets the line go to it's default state which is a 1 or HIGH

## Phases of the I2C Transfer
- Phase 1: Start Conditions
- Phase 2: 7 bit Address for Device Recognition,(I2C can be used as a common bus where multiple peripheral devices share a single bus)
- Phase 3: R/W Phase, This is the 8th data bit which allows for the I2C to determine whether the Master need to write to a register or read from a register.
- Phase 4: ACK or NACK: This phase is for any of the peripherals sharing the bus to send an ACK signal so that the master understands that there is a peripheral which has that 7 bit address and It can be written to or read from
- Phase 5: If Master Transmitter: This phase just need to repeat the same process as in Phase 2, but with an 8 bit data to be written to the peripheral register
- Else: Master Receiver: This phase is for Master to receive stuff from the Slave, Which will be discussed later.
- Phase 6: Stop Condition

## The Conditions
### Start Conditions
- This allows the Master to start the I2C data transfer, and also it makes sure that the Slave Listens in on the data being sent
- The order of pulling the Line low really matters

> [!NOTE]
> Generally, Data can only be put on the SDA line when the SCL line is held low, but this is different for the start and stop conditions, Which makes them unique from the regular Data, Address, R/W, ACK Transmissions and Receivers

- Stage 1: Pull the SDA Line LOW when the SCL Line is HIGH
- Stage 2: After a delay pull the SCL Line LOW

```c

void start_condition(void){
  CLEAR_BIT(GPIOB->ODR,6); // Bring the SCL Line Low
  delay(100000);
  CLEAR_BIT(GPIOB->ODR,5); // Bring the SDA Line Low
}
```

### Data Send Condition
- During this phase we must send both the 7 bit address and the R/W write.
- The General Algorithms works like this for a simple Data Send

- Stage 1: Ensure if the SCL is LOW from the Previous Transaction (If not make SCL go LOW), In order for us to put data on the SDA Line (Read the Above NOTE)
- Stage 2: Put the Data Bit on the SDA Line, then delay for a short time so that the SDA Line can settle
- Stage 3: Let go of the SCL Line which make it go HIGH, This creates a rising edge during which the Slave Latches the data.
- Repeat This Same Process Until the Entire 8 bit frame including the R/W bit is send

```c

void data_send(uint8_t frame){
  for(uint8_t i = 0; i <= 7; i++){
    CLEAR_BIT(GPIOB->ODR,5); // Ensure that the SCL is LOW
    uint8_t new_frame = (frame >> (7-i)) & 0x1; // Take the MSB from the given Data frame
    if (new_frame){
      SET_BIT(GPIOB->ODR,6); // Load the data into the SDA line
    }
    else{
      CLEAR_BIT(GPIOB->ODR,6); // Load the data into the SDA Line
    }
    delay(100000);
    SET_BIT(GPIOB->ODR,5); // On RISE of SCL, The Slave Featches the Data on the SDA Line
    delay(100000);
  }

  // ACK Stage
  CLEAR_BIT(GPIOB->ODR, 5); // Ensure that the SCL Line is LOW 
  SET_BIT(GPIOB->ODR, 6); // Release the SDA, So that the data from the Slave ACK can be put on the SDA Line
  delay(100000);
  SET_BIT(GPIOB->ODR, 5); // Release the SCL line

  // Read the Data from the SDA now to check ACK
  if(!(GET_BIT(GPIOB->IDR, 6))){
    CLEAR_BIT(GPIOC->ODR, 13);
  }
}
```

### ACK and NACK Conditions
- This stage is very crucial to evaluate whether a Peripheral is ready to accept data or whether a peripheral has accepted the data.
- Without the ACK Stage, We won't know for sure whether the Peripheral is working or not.

- Stage 1: After the Data Send Stage the SCL is HIGH, pull the SCL LOW (Ensure SCL is LOW)
- Stage 2: Let the SDA Line go HIGH (This is again Crucial in Order Due to the NOTE and The Significance of Start and Stop Conditions, Also Letting the SDA Line Go HIGH doesn't necessarily mean that it goes HIGH, it just means that the Master has now given control to the Slave for ACK, During SCL Low Period in Stage 1 itself the Slave pulled the line low, We just have to let go of the line to check if whether The master is the one holding the line low or the Slave Actually held the Line low and ACK'ed the Transmission).. Add a delay here
- Stage 3: Let the SCL Go HIGH and then Read the SDA Line is pulled low by the Slave in order to ACK the Transmission.
- Stage 4: Read the SDA to check the ACK or NACK, while the SCL is HIGH

### Stop Condition
- This stage stops the transmission
- Stage 1: Pull the SCL LOW, and then Pull the SDA Line LOW.
- Stage 2: After a delay Let go of the SCL Line HIGH
- Stage 3: Finally Let go of the SDA Line HIGH, In order to create a STOP Condition

```c

void stop_condition(){
  CLEAR_BIT(GPIOB->ODR, 5); // Ensure that the Clock is Low
  CLEAR_BIT(GPIOB->ODR, 6); // Bring the SDA Low
  SET_BIT(GPIOB->ODR, 5); // Clock the SCL HIGH
  delay(100000);
  SET_BIT(GPIOB->ODR, 6); // Let the SDA Go high during SCL High
}
```

### Repeated Start
- After the Ninth ACK Clock Pulse If we wanna start again but this time with a different direction of data tranfer we have to begin the transfer again, hence we have to perform a repeated start to make sure that the Lines are not lost to other peripherals

- Stage 1: Ensure SCL is Low
- Stage 2: Let SDA go HIGH
- Stage 3: Let SCL go HIGH
- Stage 4: Pull SDA Low to have Start Condition
- Stage 5: Pull SCL Low to have the complete Start condition

```c

// Used when we particularly change the order of data transfer from Read to Write or Write to Read
void repeated_start(void){
  CLEAR_BIT(GPIOB->ODR, 5); // Ensure that the SCL Line is low
  SET_BIT(GPIOB->ODR, 6); // Release the SDA Line
  delay(100000);
  SET_BIT(GPIOB->ODR, 5); // Release the SCL Line
  delay(100000);
  CLEAR_BIT(GPIOB->ODR, 6); // Pull the SDA Line down when the SCL Line is high to Ensure Repeated Start
  delay(100000);
}
```

### Data Receive
- Data Receive Functions similar to data send, But this time the SDA line is controlled by Slave
- Stage 1: Ensure SCL is LOW
- Stage 2: Ensure SDA is Let go HIGH
- Stage 3: Delay for a bit for the SDA Line to Settle with the data from the Slave
- Stage 4: Clock SCL High and then read the data from the SDA
- Stage 5: Repeat the stages for 8 time for the entire data frame.

- NACK after the data receive is required
- Stage 1: Ensure the SCL line is low
- Stage 2: Let the SDA Line go high for NACK Conditions
- Stage 3: Clock the SCL High for the Slave to receive the NACK
- Stage 4: Delay, Bring the SCL Low
- Stage 5: Apply Stop Condt

```c

void data_receive(void){
  uint8_t data_frame = 0; // Init data_frame to zero
  for(uint8_t i = 0; i < 8; i++){
    CLEAR_BIT(GPIOB->ODR, 5); // Ensure the SCL Line Low, During this step the Slave puts the data on th SDA Line
    delay(1000000);
    SET_BIT(GPIOB->ODR, 5); // Release the Clock to Create a RISE
    delay(1000000);
    data_frame = (data_frame << 1) | GET_BIT(GPIOB->IDR, 6); // Read the data from the SDA Line
  }
  if (data_frame == 0x70){
    CLEAR_BIT(GPIOC->ODR, 13);
  }
  CLEAR_BIT(GPIOB->ODR, 5); // Ensure that SCL is LOW
  SET_BIT(GPIOB->ODR, 6); // Make the NACK on SDA
  delay(100000);
  SET_BIT(GPIOB->ODR, 5); // Let the SCL go High and Clock it, The slave registers the NACK
}
```

