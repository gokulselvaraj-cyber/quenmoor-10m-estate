      * ==================================================================
      * COPYBOOK : ACCL05YM - APAC1LIABILITY ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCL05YM.
           05  ACCL-REC-TYPE        PIC X(2).
           05  ACCL-ACCUMULATION-NO       PIC X(12).
           05  ACCL-LIABILITY-REF         PIC X(10).
           05  ACCL-QUANTITY              PIC S9(9) COMP.
           05  ACCL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ACCL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCL-CARGO-CLASS           PIC X(4).
           05  ACCL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ACCL-PORT-OF-DISCHARGE     PIC X(5).
           05  ACCL-STATUS-CODE           PIC X(3).
           05  ACCL-INSURED-NAME          PIC X(60).
           05  ACCL-CURRENCY-CODE         PIC X(3).
           05  ACCL-FILLER          PIC X(38).
