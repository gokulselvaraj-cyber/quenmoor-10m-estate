      * ==================================================================
      * COPYBOOK : CURI028R - NORDIC INLAND CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURI028R.
           05  CURI-REC-TYPE        PIC X(2).
           05  CURI-CURRENCY-NO           PIC X(12).
           05  CURI-INLAND-REF            PIC X(12).
           05  CURI-UPDATED-TS            PIC X(26).
           05  CURI-CANCELLED-FLAG        PIC X.
           05  CURI-SETTLEMENT-DATE       PIC 9(8).
           05  CURI-SETTLEMENT-DATE-R REDEFINES CURI-SETTLEMENT-DATE.
               10  CURI-YYYY  PIC 9(4).
               10  CURI-MM    PIC 99.
               10  CURI-DD    PIC 99.
           05  CURI-CREATED-TS            PIC X(26).
           05  CURI-CURRENCY-CODE         PIC X(3).
           05  CURI-COUNTRY-CODE          PIC X(2).
           05  CURI-EXPIRY-DATE           PIC 9(8).
           05  CURI-EXPIRY-DATE-R REDEFINES CURI-EXPIRY-DATE.
               10  CURI-YYYY  PIC 9(4).
               10  CURI-MM    PIC 99.
               10  CURI-DD    PIC 99.
           05  CURI-FILLER          PIC X(19).
