      * ==================================================================
      * COPYBOOK : LEDS005P - STORAGE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDS005P.
           05  LEDS-REC-TYPE        PIC X(2).
           05  LEDS-LEDGER-NO             PIC X(12).
           05  LEDS-STORAGE-REF           PIC X(16).
           05  LEDS-EXPIRY-DATE           PIC 9(8).
           05  LEDS-EXPIRY-DATE-R REDEFINES LEDS-EXPIRY-DATE.
               10  LEDS-YYYY  PIC 9(4).
               10  LEDS-MM    PIC 99.
               10  LEDS-DD    PIC 99.
           05  LEDS-APPROVED-FLAG         PIC X.
           05  LEDS-CONTACT-EMAIL         PIC X(80).
           05  LEDS-BROKER-REF            PIC X(14).
           05  LEDS-SURVEYOR-REF          PIC X(12).
           05  LEDS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDS-PORT-OF-LOADING       PIC X(5).
           05  LEDS-FILLER          PIC X(29).
