      * ==================================================================
      * COPYBOOK : LIML0082 - LIABILITY LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIML0082.
           05  LIML-REC-TYPE        PIC X(2).
           05  LIML-LIMIT-NO              PIC X(12).
           05  LIML-LIABILITY-REF         PIC X(12).
           05  LIML-CARGO-CLASS           PIC X(4).
           05  LIML-COUNTRY-CODE          PIC X(2).
           05  LIML-VOYAGE-REF            PIC X(16).
           05  LIML-CURRENCY-CODE         PIC X(3).
           05  LIML-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LIML-PORT-OF-LOADING       PIC X(5).
           05  LIML-PORT-OF-DISCHARGE     PIC X(5).
           05  LIML-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIML-APPROVED-FLAG         PIC X.
           05  LIML-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LIML-FILLER          PIC X(18).
