      * ==================================================================
      * COPYBOOK : LEDS02DP - NORDIC STORAGE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDS02DP.
           05  LEDS-REC-TYPE        PIC X(2).
           05  LEDS-LEDGER-NO             PIC X(12).
           05  LEDS-STORAGE-REF           PIC X(16).
           05  LEDS-CANCELLED-FLAG        PIC X.
           05  LEDS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDS-VOYAGE-REF            PIC X(16).
           05  LEDS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDS-STATUS-CODE           PIC X(3).
           05  LEDS-QUANTITY              PIC S9(9) COMP.
           05  LEDS-PERIL-CODE            PIC X(4).
           05  LEDS-BROKER-REF            PIC X(14).
           05  LEDS-TREATY-REF            PIC X(12).
           05  LEDS-INSURED-NAME          PIC X(60).
           05  LEDS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LEDS-LINE-COUNT            PIC S9(9) COMP.
           05  LEDS-FILLER          PIC X(29).
