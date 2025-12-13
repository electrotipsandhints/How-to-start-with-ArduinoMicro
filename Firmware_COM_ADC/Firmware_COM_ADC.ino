/* Two ASCII bytes reception to manage the signal adquisition from channels (0, 1 or 2)
Credits to lmnieto2@ujaen.es, 2025
*/

# define ADC	'A'	// The command A defines the Analog to digital conversion action. 

void setup() 
{
  // Communications
  Serial.begin(9600);
  while (!Serial);  // Wait till serial port is ready
}

void loop() 
{
	if (Serial.available() > 1) // Check if there is something in the serial port
	{
		// Binary reading of two ASCII characters (the faster for little amount of data)
		// Reception by arduino does not need from termination character
		char b1 = Serial.read(); 
		char b2 = Serial.read(); 
				
		int channel;

		if (b1 == ADC) // Check that the first character is an 'A'
		{
			switch (b2) // the second character defined the channel to read
			{
				case '0': 
					channel= A0; 
					break;
				case '1':
					channel= A1;
					break;
				default:
					channel= A2; 
			}
			uint16_t value = analogRead(channel); // Analog to digital conversion
			Serial.println(value); // Value is sent to the serial port with a \n at the end (it is needed for VISA)
			delay(10);
		}
	}
}