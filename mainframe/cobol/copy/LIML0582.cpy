      * ==================================================================
      * COPYBOOK : LIML0582 - EMEA1LIABILITY LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIML0582.
           05  LIML-REC-TYPE        PIC X(2).
           05  LIML-LIMIT-NO              PIC X(12).
           05  LIML-LIABILITY-REF         PIC X(10).
           05  LIML-VOYAGE-REF            PIC X(16).
           05  LIML-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIML-SETTLEMENT-DATE       PIC 9(8).
           05  LIML-SETTLEMENT-DATE-R REDEFINES LIML-SETTLEMENT-DATE.
               10  LIML-YYYY  PIC 9(4).
               10  LIML-MM    PIC 99.
               10  LIML-DD    PIC 99.
           05  LIML-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LIML-REMARKS               PIC X(120).
           05  LIML-PERIL-CODE            PIC X(4).
           05  LIML-SURVEYOR-REF          PIC X(12).
           05  LIML-CURRENCY-CODE         PIC X(3).
           05  LIML-LIEN-FLAG             PIC X.
           05  LIML-BROKER-REF            PIC X(14).
           05  LIML-FILLER          PIC X(18).
