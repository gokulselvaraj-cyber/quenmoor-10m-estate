      * ==================================================================
      * COPYBOOK : LEDS06TP - NORDIC1STORAGE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDS06TP.
           05  LEDS-REC-TYPE        PIC X(2).
           05  LEDS-LEDGER-NO             PIC X(12).
           05  LEDS-STORAGE-REF           PIC X(10).
           05  LEDS-EXPIRY-DATE           PIC 9(8).
           05  LEDS-EXPIRY-DATE-R REDEFINES LEDS-EXPIRY-DATE.
               10  LEDS-YYYY  PIC 9(4).
               10  LEDS-MM    PIC 99.
               10  LEDS-DD    PIC 99.
           05  LEDS-COUNTRY-CODE          PIC X(2).
           05  LEDS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LEDS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LEDS-BROKER-REF            PIC X(14).
           05  LEDS-CONTACT-EMAIL         PIC X(80).
           05  LEDS-VESSEL-NAME           PIC X(40).
           05  LEDS-SURVEYOR-REF          PIC X(12).
           05  LEDS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LEDS-CURRENCY-CODE         PIC X(3).
           05  LEDS-FILLER          PIC X(29).
