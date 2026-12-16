      * ==================================================================
      * COPYBOOK : LEDS07XP - GULF1STORAGE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDS07XP.
           05  LEDS-REC-TYPE        PIC X(2).
           05  LEDS-LEDGER-NO             PIC X(12).
           05  LEDS-STORAGE-REF           PIC X(16).
           05  LEDS-CARGO-CLASS           PIC X(4).
           05  LEDS-PORT-OF-LOADING       PIC X(5).
           05  LEDS-COUNTRY-CODE          PIC X(2).
           05  LEDS-CONTACT-EMAIL         PIC X(80).
           05  LEDS-VOYAGE-REF            PIC X(16).
           05  LEDS-SURVEYOR-REF          PIC X(12).
           05  LEDS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LEDS-BROKER-REF            PIC X(14).
           05  LEDS-CREATED-TS            PIC X(26).
           05  LEDS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDS-FILLER          PIC X(29).
