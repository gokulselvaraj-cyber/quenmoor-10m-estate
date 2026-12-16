      * ==================================================================
      * COPYBOOK : CURL069R - AMER1LIABILITY CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURL069R.
           05  CURL-REC-TYPE        PIC X(2).
           05  CURL-CURRENCY-NO           PIC X(12).
           05  CURL-LIABILITY-REF         PIC X(10).
           05  CURL-LINE-COUNT            PIC S9(9) COMP.
           05  CURL-SETTLEMENT-DATE       PIC 9(8).
           05  CURL-SETTLEMENT-DATE-R REDEFINES CURL-SETTLEMENT-DATE.
               10  CURL-YYYY  PIC 9(4).
               10  CURL-MM    PIC 99.
               10  CURL-DD    PIC 99.
           05  CURL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CURL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURL-UPDATED-TS            PIC X(26).
           05  CURL-CANCELLED-FLAG        PIC X.
           05  CURL-CREATED-TS            PIC X(26).
           05  CURL-EFFECTIVE-DATE        PIC 9(8).
           05  CURL-EFFECTIVE-DATE-R REDEFINES CURL-EFFECTIVE-DATE.
               10  CURL-YYYY  PIC 9(4).
               10  CURL-MM    PIC 99.
               10  CURL-DD    PIC 99.
           05  CURL-VESSEL-NAME           PIC X(40).
           05  CURL-REMARKS               PIC X(120).
           05  CURL-FILLER          PIC X(31).
