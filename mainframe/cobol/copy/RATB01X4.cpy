      * ==================================================================
      * COPYBOOK : RATB01X4 - AMER BROKER RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATB01X4.
           05  RATB-REC-TYPE        PIC X(2).
           05  RATB-RATE-NO               PIC X(12).
           05  RATB-BROKER-REF            PIC X(12).
           05  RATB-QUANTITY              PIC S9(9) COMP.
           05  RATB-PRIORITY              PIC S9(9) COMP.
           05  RATB-CREATED-TS            PIC X(26).
           05  RATB-CANCELLED-FLAG        PIC X.
           05  RATB-PORT-OF-DISCHARGE     PIC X(5).
           05  RATB-CARGO-CLASS           PIC X(4).
           05  RATB-CREATED-BY            PIC X(12).
           05  RATB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RATB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RATB-CURRENCY-CODE         PIC X(3).
           05  RATB-FILLER          PIC X(32).
