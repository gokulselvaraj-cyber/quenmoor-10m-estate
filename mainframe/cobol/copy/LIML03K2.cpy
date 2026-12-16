      * ==================================================================
      * COPYBOOK : LIML03K2 - GULF LIABILITY LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIML03K2.
           05  LIML-REC-TYPE        PIC X(2).
           05  LIML-LIMIT-NO              PIC X(12).
           05  LIML-LIABILITY-REF         PIC X(12).
           05  LIML-CARGO-CLASS           PIC X(4).
           05  LIML-PERIL-CODE            PIC X(4).
           05  LIML-CREATED-TS            PIC X(26).
           05  LIML-CANCELLED-FLAG        PIC X.
           05  LIML-QUANTITY              PIC S9(9) COMP.
           05  LIML-COUNTRY-CODE          PIC X(2).
           05  LIML-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIML-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LIML-EFFECTIVE-DATE        PIC 9(8).
           05  LIML-EFFECTIVE-DATE-R REDEFINES LIML-EFFECTIVE-DATE.
               10  LIML-YYYY  PIC 9(4).
               10  LIML-MM    PIC 99.
               10  LIML-DD    PIC 99.
           05  LIML-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIML-FILLER          PIC X(18).
