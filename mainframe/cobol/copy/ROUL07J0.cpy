      * ==================================================================
      * COPYBOOK : ROUL07J0 - IBERIA1LIABILITY ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUL07J0.
           05  ROUL-REC-TYPE        PIC X(2).
           05  ROUL-ROUTE-NO              PIC X(12).
           05  ROUL-LIABILITY-REF         PIC X(10).
           05  ROUL-BROKER-REF            PIC X(14).
           05  ROUL-PORT-OF-DISCHARGE     PIC X(5).
           05  ROUL-VOYAGE-REF            PIC X(16).
           05  ROUL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUL-PRIORITY              PIC S9(9) COMP.
           05  ROUL-TREATY-REF            PIC X(12).
           05  ROUL-SETTLEMENT-DATE       PIC 9(8).
           05  ROUL-SETTLEMENT-DATE-R REDEFINES ROUL-SETTLEMENT-DATE.
               10  ROUL-YYYY  PIC 9(4).
               10  ROUL-MM    PIC 99.
               10  ROUL-DD    PIC 99.
           05  ROUL-UPDATED-TS            PIC X(26).
           05  ROUL-PERIL-CODE            PIC X(4).
           05  ROUL-PORT-OF-LOADING       PIC X(5).
           05  ROUL-FILLER          PIC X(28).
