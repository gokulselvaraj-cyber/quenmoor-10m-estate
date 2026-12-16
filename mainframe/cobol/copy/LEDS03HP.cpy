      * ==================================================================
      * COPYBOOK : LEDS03HP - GULF STORAGE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDS03HP.
           05  LEDS-REC-TYPE        PIC X(2).
           05  LEDS-LEDGER-NO             PIC X(12).
           05  LEDS-STORAGE-REF           PIC X(10).
           05  LEDS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDS-INSURED-NAME          PIC X(60).
           05  LEDS-SETTLEMENT-DATE       PIC 9(8).
           05  LEDS-SETTLEMENT-DATE-R REDEFINES LEDS-SETTLEMENT-DATE.
               10  LEDS-YYYY  PIC 9(4).
               10  LEDS-MM    PIC 99.
               10  LEDS-DD    PIC 99.
           05  LEDS-STATUS-CODE           PIC X(3).
           05  LEDS-PERIL-CODE            PIC X(4).
           05  LEDS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LEDS-REMARKS               PIC X(120).
           05  LEDS-TREATY-REF            PIC X(12).
           05  LEDS-BROKER-REF            PIC X(14).
           05  LEDS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDS-FILLER          PIC X(29).
