      * ==================================================================
      * COPYBOOK : COVO00SI - EMEA OFFSHORE COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVO00SI.
           05  COVO-REC-TYPE        PIC X(2).
           05  COVO-COVERAGE-NO           PIC X(12).
           05  COVO-OFFSHORE-REF          PIC X(10).
           05  COVO-CANCELLED-FLAG        PIC X.
           05  COVO-STATUS-CODE           PIC X(3).
           05  COVO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COVO-SETTLEMENT-DATE       PIC 9(8).
           05  COVO-SETTLEMENT-DATE-R REDEFINES COVO-SETTLEMENT-DATE.
               10  COVO-YYYY  PIC 9(4).
               10  COVO-MM    PIC 99.
               10  COVO-DD    PIC 99.
           05  COVO-VOYAGE-REF            PIC X(16).
           05  COVO-REMARKS               PIC X(120).
           05  COVO-LIEN-FLAG             PIC X.
           05  COVO-TREATY-REF            PIC X(12).
           05  COVO-COUNTRY-CODE          PIC X(2).
           05  COVO-QUANTITY              PIC S9(9) COMP.
           05  COVO-PORT-OF-DISCHARGE     PIC X(5).
           05  COVO-FILLER          PIC X(34).
