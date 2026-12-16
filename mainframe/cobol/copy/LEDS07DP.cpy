      * ==================================================================
      * COPYBOOK : LEDS07DP - IBERIA1STORAGE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDS07DP.
           05  LEDS-REC-TYPE        PIC X(2).
           05  LEDS-LEDGER-NO             PIC X(12).
           05  LEDS-STORAGE-REF           PIC X(10).
           05  LEDS-PRIORITY              PIC S9(9) COMP.
           05  LEDS-CANCELLED-FLAG        PIC X.
           05  LEDS-VOYAGE-REF            PIC X(16).
           05  LEDS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDS-COUNTRY-CODE          PIC X(2).
           05  LEDS-STATUS-CODE           PIC X(3).
           05  LEDS-PORT-OF-DISCHARGE     PIC X(5).
           05  LEDS-PERIL-CODE            PIC X(4).
           05  LEDS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LEDS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDS-FILLER          PIC X(29).
