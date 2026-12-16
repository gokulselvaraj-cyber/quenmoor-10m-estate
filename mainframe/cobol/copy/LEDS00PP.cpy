      * ==================================================================
      * COPYBOOK : LEDS00PP - EMEA STORAGE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDS00PP.
           05  LEDS-REC-TYPE        PIC X(2).
           05  LEDS-LEDGER-NO             PIC X(12).
           05  LEDS-STORAGE-REF           PIC X(10).
           05  LEDS-APPROVED-FLAG         PIC X.
           05  LEDS-VOYAGE-REF            PIC X(16).
           05  LEDS-COUNTRY-CODE          PIC X(2).
           05  LEDS-CARGO-CLASS           PIC X(4).
           05  LEDS-PORT-OF-DISCHARGE     PIC X(5).
           05  LEDS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LEDS-SURVEYOR-REF          PIC X(12).
           05  LEDS-PRIORITY              PIC S9(9) COMP.
           05  LEDS-TREATY-REF            PIC X(12).
           05  LEDS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LEDS-FILLER          PIC X(29).
