      * ==================================================================
      * COPYBOOK : LIML05S2 - APAC1LIABILITY LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIML05S2.
           05  LIML-REC-TYPE        PIC X(2).
           05  LIML-LIMIT-NO              PIC X(12).
           05  LIML-LIABILITY-REF         PIC X(12).
           05  LIML-CANCELLED-FLAG        PIC X.
           05  LIML-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIML-EFFECTIVE-DATE        PIC 9(8).
           05  LIML-EFFECTIVE-DATE-R REDEFINES LIML-EFFECTIVE-DATE.
               10  LIML-YYYY  PIC 9(4).
               10  LIML-MM    PIC 99.
               10  LIML-DD    PIC 99.
           05  LIML-CONTACT-EMAIL         PIC X(80).
           05  LIML-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LIML-PRIORITY              PIC S9(9) COMP.
           05  LIML-BROKER-REF            PIC X(14).
           05  LIML-PORT-OF-DISCHARGE     PIC X(5).
           05  LIML-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LIML-FILLER          PIC X(18).
