      * ==================================================================
      * COPYBOOK : ACCL022M - AMER LIABILITY ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCL022M.
           05  ACCL-REC-TYPE        PIC X(2).
           05  ACCL-ACCUMULATION-NO       PIC X(12).
           05  ACCL-LIABILITY-REF         PIC X(16).
           05  ACCL-LINE-COUNT            PIC S9(9) COMP.
           05  ACCL-CURRENCY-CODE         PIC X(3).
           05  ACCL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ACCL-CREATED-TS            PIC X(26).
           05  ACCL-STATUS-CODE           PIC X(3).
           05  ACCL-CANCELLED-FLAG        PIC X.
           05  ACCL-INSURED-NAME          PIC X(60).
           05  ACCL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ACCL-UPDATED-TS            PIC X(26).
           05  ACCL-BROKER-REF            PIC X(14).
           05  ACCL-FILLER          PIC X(38).
