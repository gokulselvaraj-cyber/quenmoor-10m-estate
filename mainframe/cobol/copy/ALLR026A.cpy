      * ==================================================================
      * COPYBOOK : ALLR026A - AMER REINSURANCE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLR026A.
           05  ALLR-REC-TYPE        PIC X(2).
           05  ALLR-ALLOCATION-NO         PIC X(12).
           05  ALLR-REINSURANCE-REF       PIC X(10).
           05  ALLR-CREATED-TS            PIC X(26).
           05  ALLR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ALLR-PORT-OF-DISCHARGE     PIC X(5).
           05  ALLR-APPROVED-FLAG         PIC X.
           05  ALLR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ALLR-SETTLEMENT-DATE       PIC 9(8).
           05  ALLR-SETTLEMENT-DATE-R REDEFINES ALLR-SETTLEMENT-DATE.
               10  ALLR-YYYY  PIC 9(4).
               10  ALLR-MM    PIC 99.
               10  ALLR-DD    PIC 99.
           05  ALLR-PORT-OF-LOADING       PIC X(5).
           05  ALLR-EFFECTIVE-DATE        PIC 9(8).
           05  ALLR-EFFECTIVE-DATE-R REDEFINES ALLR-EFFECTIVE-DATE.
               10  ALLR-YYYY  PIC 9(4).
               10  ALLR-MM    PIC 99.
               10  ALLR-DD    PIC 99.
           05  ALLR-FILLER          PIC X(26).
