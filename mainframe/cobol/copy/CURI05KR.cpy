      * ==================================================================
      * COPYBOOK : CURI05KR - APAC1INLAND CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURI05KR.
           05  CURI-REC-TYPE        PIC X(2).
           05  CURI-CURRENCY-NO           PIC X(12).
           05  CURI-INLAND-REF            PIC X(10).
           05  CURI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CURI-UPDATED-TS            PIC X(26).
           05  CURI-VOYAGE-REF            PIC X(16).
           05  CURI-EFFECTIVE-DATE        PIC 9(8).
           05  CURI-EFFECTIVE-DATE-R REDEFINES CURI-EFFECTIVE-DATE.
               10  CURI-YYYY  PIC 9(4).
               10  CURI-MM    PIC 99.
               10  CURI-DD    PIC 99.
           05  CURI-EXPIRY-DATE           PIC 9(8).
           05  CURI-EXPIRY-DATE-R REDEFINES CURI-EXPIRY-DATE.
               10  CURI-YYYY  PIC 9(4).
               10  CURI-MM    PIC 99.
               10  CURI-DD    PIC 99.
           05  CURI-PERIL-CODE            PIC X(4).
           05  CURI-SETTLEMENT-DATE       PIC 9(8).
           05  CURI-SETTLEMENT-DATE-R REDEFINES CURI-SETTLEMENT-DATE.
               10  CURI-YYYY  PIC 9(4).
               10  CURI-MM    PIC 99.
               10  CURI-DD    PIC 99.
           05  CURI-FILLER          PIC X(19).
