      * ==================================================================
      * COPYBOOK : LEDS05PP - APAC1STORAGE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDS05PP.
           05  LEDS-REC-TYPE        PIC X(2).
           05  LEDS-LEDGER-NO             PIC X(12).
           05  LEDS-STORAGE-REF           PIC X(16).
           05  LEDS-PORT-OF-DISCHARGE     PIC X(5).
           05  LEDS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LEDS-STATUS-CODE           PIC X(3).
           05  LEDS-CARGO-CLASS           PIC X(4).
           05  LEDS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDS-EFFECTIVE-DATE        PIC 9(8).
           05  LEDS-EFFECTIVE-DATE-R REDEFINES LEDS-EFFECTIVE-DATE.
               10  LEDS-YYYY  PIC 9(4).
               10  LEDS-MM    PIC 99.
               10  LEDS-DD    PIC 99.
           05  LEDS-CONTACT-EMAIL         PIC X(80).
           05  LEDS-FILLER          PIC X(29).
