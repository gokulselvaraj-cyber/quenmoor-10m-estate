      * ==================================================================
      * COPYBOOK : SHIL03PM - GULF LIABILITY SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIL03PM.
           05  SHIL-REC-TYPE        PIC X(2).
           05  SHIL-SHIPMENT-NO           PIC X(12).
           05  SHIL-LIABILITY-REF         PIC X(10).
           05  SHIL-EFFECTIVE-DATE        PIC 9(8).
           05  SHIL-EFFECTIVE-DATE-R REDEFINES SHIL-EFFECTIVE-DATE.
               10  SHIL-YYYY  PIC 9(4).
               10  SHIL-MM    PIC 99.
               10  SHIL-DD    PIC 99.
           05  SHIL-CANCELLED-FLAG        PIC X.
           05  SHIL-PERIL-CODE            PIC X(4).
           05  SHIL-VESSEL-NAME           PIC X(40).
           05  SHIL-PORT-OF-LOADING       PIC X(5).
           05  SHIL-LINE-COUNT            PIC S9(9) COMP.
           05  SHIL-SETTLEMENT-DATE       PIC 9(8).
           05  SHIL-SETTLEMENT-DATE-R REDEFINES SHIL-SETTLEMENT-DATE.
               10  SHIL-YYYY  PIC 9(4).
               10  SHIL-MM    PIC 99.
               10  SHIL-DD    PIC 99.
           05  SHIL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SHIL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SHIL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SHIL-PORT-OF-DISCHARGE     PIC X(5).
           05  SHIL-FILLER          PIC X(26).
