      * ==================================================================
      * COPYBOOK : DEDL062J - APAC1LIABILITY DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDL062J.
           05  DEDL-REC-TYPE        PIC X(2).
           05  DEDL-DEDUCTIBLE-NO         PIC X(12).
           05  DEDL-LIABILITY-REF         PIC X(16).
           05  DEDL-INSURED-NAME          PIC X(60).
           05  DEDL-CANCELLED-FLAG        PIC X.
           05  DEDL-PORT-OF-DISCHARGE     PIC X(5).
           05  DEDL-REMARKS               PIC X(120).
           05  DEDL-SETTLEMENT-DATE       PIC 9(8).
           05  DEDL-SETTLEMENT-DATE-R REDEFINES DEDL-SETTLEMENT-DATE.
               10  DEDL-YYYY  PIC 9(4).
               10  DEDL-MM    PIC 99.
               10  DEDL-DD    PIC 99.
           05  DEDL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEDL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEDL-PORT-OF-LOADING       PIC X(5).
           05  DEDL-STATUS-CODE           PIC X(3).
           05  DEDL-EXPIRY-DATE           PIC 9(8).
           05  DEDL-EXPIRY-DATE-R REDEFINES DEDL-EXPIRY-DATE.
               10  DEDL-YYYY  PIC 9(4).
               10  DEDL-MM    PIC 99.
               10  DEDL-DD    PIC 99.
           05  DEDL-FILLER          PIC X(35).
