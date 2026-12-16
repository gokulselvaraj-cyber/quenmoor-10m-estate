      * ==================================================================
      * COPYBOOK : LIML06W2 - NORDIC1LIABILITY LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIML06W2.
           05  LIML-REC-TYPE        PIC X(2).
           05  LIML-LIMIT-NO              PIC X(12).
           05  LIML-LIABILITY-REF         PIC X(16).
           05  LIML-QUANTITY              PIC S9(9) COMP.
           05  LIML-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIML-CREATED-TS            PIC X(26).
           05  LIML-CURRENCY-CODE         PIC X(3).
           05  LIML-PERIL-CODE            PIC X(4).
           05  LIML-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIML-APPROVED-FLAG         PIC X.
           05  LIML-TREATY-REF            PIC X(12).
           05  LIML-BROKER-REF            PIC X(14).
           05  LIML-COUNTRY-CODE          PIC X(2).
           05  LIML-CONTACT-EMAIL         PIC X(80).
           05  LIML-FILLER          PIC X(18).
