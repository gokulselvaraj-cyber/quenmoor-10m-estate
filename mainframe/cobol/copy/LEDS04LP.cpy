      * ==================================================================
      * COPYBOOK : LEDS04LP - LEVANT STORAGE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDS04LP.
           05  LEDS-REC-TYPE        PIC X(2).
           05  LEDS-LEDGER-NO             PIC X(12).
           05  LEDS-STORAGE-REF           PIC X(16).
           05  LEDS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LEDS-QUANTITY              PIC S9(9) COMP.
           05  LEDS-PRIORITY              PIC S9(9) COMP.
           05  LEDS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDS-SURVEYOR-REF          PIC X(12).
           05  LEDS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDS-TREATY-REF            PIC X(12).
           05  LEDS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDS-CONTACT-EMAIL         PIC X(80).
           05  LEDS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LEDS-CURRENCY-CODE         PIC X(3).
           05  LEDS-FILLER          PIC X(29).
