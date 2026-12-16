      * ==================================================================
      * COPYBOOK : LIML0802 - GULF1LIABILITY LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIML0802.
           05  LIML-REC-TYPE        PIC X(2).
           05  LIML-LIMIT-NO              PIC X(12).
           05  LIML-LIABILITY-REF         PIC X(10).
           05  LIML-CANCELLED-FLAG        PIC X.
           05  LIML-INSURED-NAME          PIC X(60).
           05  LIML-QUANTITY              PIC S9(9) COMP.
           05  LIML-PORT-OF-DISCHARGE     PIC X(5).
           05  LIML-CONTACT-EMAIL         PIC X(80).
           05  LIML-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIML-APPROVED-FLAG         PIC X.
           05  LIML-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LIML-SURVEYOR-REF          PIC X(12).
           05  LIML-FILLER          PIC X(18).
