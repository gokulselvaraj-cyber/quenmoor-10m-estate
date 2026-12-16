      * ==================================================================
      * COPYBOOK : LIML01C2 - APAC LIABILITY LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIML01C2.
           05  LIML-REC-TYPE        PIC X(2).
           05  LIML-LIMIT-NO              PIC X(12).
           05  LIML-LIABILITY-REF         PIC X(16).
           05  LIML-REMARKS               PIC X(120).
           05  LIML-CURRENCY-CODE         PIC X(3).
           05  LIML-EXPIRY-DATE           PIC 9(8).
           05  LIML-EXPIRY-DATE-R REDEFINES LIML-EXPIRY-DATE.
               10  LIML-YYYY  PIC 9(4).
               10  LIML-MM    PIC 99.
               10  LIML-DD    PIC 99.
           05  LIML-PORT-OF-LOADING       PIC X(5).
           05  LIML-LIEN-FLAG             PIC X.
           05  LIML-CREATED-TS            PIC X(26).
           05  LIML-COUNTRY-CODE          PIC X(2).
           05  LIML-CARGO-CLASS           PIC X(4).
           05  LIML-FILLER          PIC X(18).
