      * ==================================================================
      * COPYBOOK : CURL041R - BALTIC LIABILITY CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURL041R.
           05  CURL-REC-TYPE        PIC X(2).
           05  CURL-CURRENCY-NO           PIC X(12).
           05  CURL-LIABILITY-REF         PIC X(12).
           05  CURL-TREATY-REF            PIC X(12).
           05  CURL-LINE-COUNT            PIC S9(9) COMP.
           05  CURL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CURL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CURL-EFFECTIVE-DATE        PIC 9(8).
           05  CURL-EFFECTIVE-DATE-R REDEFINES CURL-EFFECTIVE-DATE.
               10  CURL-YYYY  PIC 9(4).
               10  CURL-MM    PIC 99.
               10  CURL-DD    PIC 99.
           05  CURL-VOYAGE-REF            PIC X(16).
           05  CURL-COUNTRY-CODE          PIC X(2).
           05  CURL-SETTLEMENT-DATE       PIC 9(8).
           05  CURL-SETTLEMENT-DATE-R REDEFINES CURL-SETTLEMENT-DATE.
               10  CURL-YYYY  PIC 9(4).
               10  CURL-MM    PIC 99.
               10  CURL-DD    PIC 99.
           05  CURL-CARGO-CLASS           PIC X(4).
           05  CURL-REMARKS               PIC X(120).
           05  CURL-UPDATED-TS            PIC X(26).
           05  CURL-BROKER-REF            PIC X(14).
           05  CURL-FILLER          PIC X(31).
