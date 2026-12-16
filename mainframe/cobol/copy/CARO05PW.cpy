      * ==================================================================
      * COPYBOOK : CARO05PW - APAC1OFFSHORE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARO05PW.
           05  CARO-REC-TYPE        PIC X(2).
           05  CARO-CARRIER-NO            PIC X(12).
           05  CARO-OFFSHORE-REF          PIC X(12).
           05  CARO-TREATY-REF            PIC X(12).
           05  CARO-PERIL-CODE            PIC X(4).
           05  CARO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CARO-INSURED-NAME          PIC X(60).
           05  CARO-UPDATED-TS            PIC X(26).
           05  CARO-EFFECTIVE-DATE        PIC 9(8).
           05  CARO-EFFECTIVE-DATE-R REDEFINES CARO-EFFECTIVE-DATE.
               10  CARO-YYYY  PIC 9(4).
               10  CARO-MM    PIC 99.
               10  CARO-DD    PIC 99.
           05  CARO-CANCELLED-FLAG        PIC X.
           05  CARO-EXPIRY-DATE           PIC 9(8).
           05  CARO-EXPIRY-DATE-R REDEFINES CARO-EXPIRY-DATE.
               10  CARO-YYYY  PIC 9(4).
               10  CARO-MM    PIC 99.
               10  CARO-DD    PIC 99.
           05  CARO-FILLER          PIC X(36).
