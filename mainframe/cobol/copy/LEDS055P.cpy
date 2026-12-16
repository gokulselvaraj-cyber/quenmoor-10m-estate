      * ==================================================================
      * COPYBOOK : LEDS055P - EMEA1STORAGE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDS055P.
           05  LEDS-REC-TYPE        PIC X(2).
           05  LEDS-LEDGER-NO             PIC X(12).
           05  LEDS-STORAGE-REF           PIC X(16).
           05  LEDS-APPROVED-FLAG         PIC X.
           05  LEDS-CANCELLED-FLAG        PIC X.
           05  LEDS-CURRENCY-CODE         PIC X(3).
           05  LEDS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LEDS-PORT-OF-LOADING       PIC X(5).
           05  LEDS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LEDS-LIEN-FLAG             PIC X.
           05  LEDS-REMARKS               PIC X(120).
           05  LEDS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDS-FILLER          PIC X(29).
