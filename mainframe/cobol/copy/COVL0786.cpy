      * ==================================================================
      * COPYBOOK : COVL0786 - IBERIA1LIABILITY COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVL0786.
           05  COVL-REC-TYPE        PIC X(2).
           05  COVL-COVERAGE-NO           PIC X(12).
           05  COVL-LIABILITY-REF         PIC X(10).
           05  COVL-CURRENCY-CODE         PIC X(3).
           05  COVL-EXPIRY-DATE           PIC 9(8).
           05  COVL-EXPIRY-DATE-R REDEFINES COVL-EXPIRY-DATE.
               10  COVL-YYYY  PIC 9(4).
               10  COVL-MM    PIC 99.
               10  COVL-DD    PIC 99.
           05  COVL-PERIL-CODE            PIC X(4).
           05  COVL-INSURED-NAME          PIC X(60).
           05  COVL-REMARKS               PIC X(120).
           05  COVL-CREATED-BY            PIC X(12).
           05  COVL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COVL-VOYAGE-REF            PIC X(16).
           05  COVL-VESSEL-NAME           PIC X(40).
           05  COVL-TREATY-REF            PIC X(12).
           05  COVL-CREATED-TS            PIC X(26).
           05  COVL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COVL-FILLER          PIC X(22).
