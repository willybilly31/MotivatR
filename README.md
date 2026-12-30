# MotivatR
MotivatR is a small desk pet i made for Hack Club Forge. The idea came to me when i found that i was never motivated to work on projects and was low on ideas, so i thought this was a good project to keep me occupied and help my motivation.

## Features/Parts
- STM32F072CBT6 MCU
- 3 Buttons
- Buzzer
- 0.96 OLED display

## Assembly
- Buy the pcb and all the parts from the bom
- Assemble the pcb with all the parts
- Download and print the case 
- Assembly for the case is pretty straight forward you put the small part inside the bigger part and seal it with super glue to keep it shut.


## BOM 
<table>
  <thead>
    <tr>
      <th>Designator</th>
      <th>Footprint</th>
      <th>Quantity</th>
      <th>Value</th>
      <th>LCSC Part # / Link</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <td>R1</td>
      <td>0805</td>
      <td>1</td>
      <td>10k</td>
      <td>C17414</td>
    </tr>
    <tr>
      <td>R4</td>
      <td>0805</td>
      <td>1</td>
      <td>1k</td>
      <td>C17513</td>
    </tr>
    <tr>
      <td>C6, C9</td>
      <td>0805</td>
      <td>2</td>
      <td>4.7µF</td>
      <td>C1779</td>
    </tr>
    <tr>
      <td>R2, R3</td>
      <td>0805</td>
      <td>2</td>
      <td>5.1k</td>
      <td>C27834</td>
    </tr>
    <tr>
      <td>C1, C10, C4</td>
      <td>0805</td>
      <td>3</td>
      <td>1µF</td>
      <td>C28323</td>
    </tr>
    <tr>
      <td>J1</td>
      <td>USB_C_Receptacle_GCT_USB4105-xx-A_16P_TopMnt_Horizontal</td>
      <td>1</td>
      <td>USB4105-GF-A-120</td>
      <td>C3020560</td>
    </tr>
    <tr>
      <td>C11, C2, C5, C7, C8</td>
      <td>0805</td>
      <td>5</td>
      <td>100nF</td>
      <td>C49678</td>
    </tr>
    <tr>
      <td>U2</td>
      <td>SOT-23-5</td>
      <td>1</td>
      <td>AP2112K-3.3</td>
      <td>C51118</td>
    </tr>
    <tr>
      <td>U3</td>
      <td>SOT-23-6</td>
      <td>1</td>
      <td>USBLC6-2SC6</td>
      <td>C7519</td>
    </tr>
    <tr>
      <td>U1</td>
      <td>LQFP-48_7x7mm_P0.5mm</td>
      <td>1</td>
      <td>STM32F072CBT6</td>
      <td>C81720</td>
    </tr>
    <tr>
      <td>C3</td>
      <td>0805</td>
      <td>1</td>
      <td>10nF</td>
      <td>C83170</td>
    </tr>
    <tr>
      <td>BZ1</td>
      <td>Buzzer_CUI_CPT-9019S-SMT</td>
      <td>1</td>
      <td>CPT-9019S-SMT-TR</td>
      <td>C95163</td>
    </tr>
    <tr>
      <td>SW1, SW2, SW3</td>
      <td>SW_SPST_B3U-3000P</td>
      <td>3</td>
      <td>SW_Push</td>
      <td>C963349</td>
    </tr>
    <tr>
      <td>SW4, SW5</td>
      <td>SW_SPST_B3U-1000P</td>
      <td>2</td>
      <td>SW_Push</td>
      <td>C963349</td>
    </tr>
    <tr>
      <td>U4</td>
      <td>ER_OLEDM0.91_1x-I2C</td>
      <td>1</td>
      <td>ER_OLEDM0.91_1x-I2C</td>
      <td><a href="https://www.aliexpress.com/item/1005008640108394.html">AliExpress</a></td>
    </tr>
  </tbody>
</table>

## Screenshots
![Front of the PCB](PCBFront.png)
![Back of the PCB](PCBBACK.png)
![Case Assembly](Case.png)
