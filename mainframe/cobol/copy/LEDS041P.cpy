      * ==================================================================
      * COPYBOOK : LEDS041P - BALTIC STORAGE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDS041P.
           05  LEDS-REC-TYPE        PIC X(2).
           05  LEDS-LEDGER-NO             PIC X(12).
           05  LEDS-STORAGE-REF           PIC X(12).
           05  LEDS-PORT-OF-LOADING       PIC X(5).
           05  LEDS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LEDS-CARGO-CLASS           PIC X(4).
           05  LEDS-VOYAGE-REF            PIC X(16).
           05  LEDS-CREATED-TS            PIC X(26).
           05  LEDS-PRIORITY              PIC S9(9) COMP.
           05  LEDS-CANCELLED-FLAG        PIC X.
           05  LEDS-EFFECTIVE-DATE        PIC 9(8).
           05  LEDS-EFFECTIVE-DATE-R REDEFINES LEDS-EFFECTIVE-DATE.
               10  LEDS-YYYY  PIC 9(4).
               10  LEDS-MM    PIC 99.
               10  LEDS-DD    PIC 99.
           05  LEDS-FILLER          PIC X(29).
