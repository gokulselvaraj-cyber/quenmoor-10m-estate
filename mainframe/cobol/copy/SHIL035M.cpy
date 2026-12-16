      * ==================================================================
      * COPYBOOK : SHIL035M - IBERIA LIABILITY SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIL035M.
           05  SHIL-REC-TYPE        PIC X(2).
           05  SHIL-SHIPMENT-NO           PIC X(12).
           05  SHIL-LIABILITY-REF         PIC X(12).
           05  SHIL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SHIL-PORT-OF-LOADING       PIC X(5).
           05  SHIL-SETTLEMENT-DATE       PIC 9(8).
           05  SHIL-SETTLEMENT-DATE-R REDEFINES SHIL-SETTLEMENT-DATE.
               10  SHIL-YYYY  PIC 9(4).
               10  SHIL-MM    PIC 99.
               10  SHIL-DD    PIC 99.
           05  SHIL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHIL-EXPIRY-DATE           PIC 9(8).
           05  SHIL-EXPIRY-DATE-R REDEFINES SHIL-EXPIRY-DATE.
               10  SHIL-YYYY  PIC 9(4).
               10  SHIL-MM    PIC 99.
               10  SHIL-DD    PIC 99.
           05  SHIL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIL-REMARKS               PIC X(120).
           05  SHIL-PORT-OF-DISCHARGE     PIC X(5).
           05  SHIL-CREATED-TS            PIC X(26).
           05  SHIL-FILLER          PIC X(26).
