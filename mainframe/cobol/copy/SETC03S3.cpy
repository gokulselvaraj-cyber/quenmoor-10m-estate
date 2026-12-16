      * ==================================================================
      * COPYBOOK : SETC03S3 - GULF CARGO SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETC03S3.
           05  SETC-REC-TYPE        PIC X(2).
           05  SETC-SETTLEMENT-NO         PIC X(12).
           05  SETC-CARGO-REF             PIC X(16).
           05  SETC-CURRENCY-CODE         PIC X(3).
           05  SETC-QUANTITY              PIC S9(9) COMP.
           05  SETC-PRIORITY              PIC S9(9) COMP.
           05  SETC-PORT-OF-LOADING       PIC X(5).
           05  SETC-LIEN-FLAG             PIC X.
           05  SETC-CANCELLED-FLAG        PIC X.
           05  SETC-REMARKS               PIC X(120).
           05  SETC-UPDATED-TS            PIC X(26).
           05  SETC-SETTLEMENT-DATE       PIC 9(8).
           05  SETC-SETTLEMENT-DATE-R REDEFINES SETC-SETTLEMENT-DATE.
               10  SETC-YYYY  PIC 9(4).
               10  SETC-MM    PIC 99.
               10  SETC-DD    PIC 99.
           05  SETC-COUNTRY-CODE          PIC X(2).
           05  SETC-FILLER          PIC X(19).
