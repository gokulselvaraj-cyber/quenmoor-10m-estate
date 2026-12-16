      * ==================================================================
      * COPYBOOK : LEDS069P - AMER1STORAGE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDS069P.
           05  LEDS-REC-TYPE        PIC X(2).
           05  LEDS-LEDGER-NO             PIC X(12).
           05  LEDS-STORAGE-REF           PIC X(16).
           05  LEDS-SETTLEMENT-DATE       PIC 9(8).
           05  LEDS-SETTLEMENT-DATE-R REDEFINES LEDS-SETTLEMENT-DATE.
               10  LEDS-YYYY  PIC 9(4).
               10  LEDS-MM    PIC 99.
               10  LEDS-DD    PIC 99.
           05  LEDS-CANCELLED-FLAG        PIC X.
           05  LEDS-SURVEYOR-REF          PIC X(12).
           05  LEDS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LEDS-APPROVED-FLAG         PIC X.
           05  LEDS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LEDS-STATUS-CODE           PIC X(3).
           05  LEDS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LEDS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDS-FILLER          PIC X(29).
