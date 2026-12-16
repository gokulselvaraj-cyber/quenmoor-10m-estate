      * ==================================================================
      * COPYBOOK : LEDS019P - APAC STORAGE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDS019P.
           05  LEDS-REC-TYPE        PIC X(2).
           05  LEDS-LEDGER-NO             PIC X(12).
           05  LEDS-STORAGE-REF           PIC X(12).
           05  LEDS-SETTLEMENT-DATE       PIC 9(8).
           05  LEDS-SETTLEMENT-DATE-R REDEFINES LEDS-SETTLEMENT-DATE.
               10  LEDS-YYYY  PIC 9(4).
               10  LEDS-MM    PIC 99.
               10  LEDS-DD    PIC 99.
           05  LEDS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LEDS-CONTACT-EMAIL         PIC X(80).
           05  LEDS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LEDS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDS-TREATY-REF            PIC X(12).
           05  LEDS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LEDS-UPDATED-TS            PIC X(26).
           05  LEDS-PERIL-CODE            PIC X(4).
           05  LEDS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDS-FILLER          PIC X(29).
