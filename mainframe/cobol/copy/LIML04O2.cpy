      * ==================================================================
      * COPYBOOK : LIML04O2 - LEVANT LIABILITY LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIML04O2.
           05  LIML-REC-TYPE        PIC X(2).
           05  LIML-LIMIT-NO              PIC X(12).
           05  LIML-LIABILITY-REF         PIC X(10).
           05  LIML-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LIML-LINE-COUNT            PIC S9(9) COMP.
           05  LIML-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LIML-LIEN-FLAG             PIC X.
           05  LIML-COUNTRY-CODE          PIC X(2).
           05  LIML-PRIORITY              PIC S9(9) COMP.
           05  LIML-CURRENCY-CODE         PIC X(3).
           05  LIML-FILLER          PIC X(18).
