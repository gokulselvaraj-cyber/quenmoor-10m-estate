      * ==================================================================
      * COPYBOOK : COVL01O6 - AMER LIABILITY COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVL01O6.
           05  COVL-REC-TYPE        PIC X(2).
           05  COVL-COVERAGE-NO           PIC X(12).
           05  COVL-LIABILITY-REF         PIC X(16).
           05  COVL-PORT-OF-DISCHARGE     PIC X(5).
           05  COVL-TREATY-REF            PIC X(12).
           05  COVL-VOYAGE-REF            PIC X(16).
           05  COVL-EFFECTIVE-DATE        PIC 9(8).
           05  COVL-EFFECTIVE-DATE-R REDEFINES COVL-EFFECTIVE-DATE.
               10  COVL-YYYY  PIC 9(4).
               10  COVL-MM    PIC 99.
               10  COVL-DD    PIC 99.
           05  COVL-CREATED-BY            PIC X(12).
           05  COVL-CURRENCY-CODE         PIC X(3).
           05  COVL-SETTLEMENT-DATE       PIC 9(8).
           05  COVL-SETTLEMENT-DATE-R REDEFINES COVL-SETTLEMENT-DATE.
               10  COVL-YYYY  PIC 9(4).
               10  COVL-MM    PIC 99.
               10  COVL-DD    PIC 99.
           05  COVL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVL-APPROVED-FLAG         PIC X.
           05  COVL-INSURED-NAME          PIC X(60).
           05  COVL-UPDATED-TS            PIC X(26).
           05  COVL-FILLER          PIC X(22).
