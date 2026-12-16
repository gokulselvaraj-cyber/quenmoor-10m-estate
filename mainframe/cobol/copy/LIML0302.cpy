      * ==================================================================
      * COPYBOOK : LIML0302 - IBERIA LIABILITY LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIML0302.
           05  LIML-REC-TYPE        PIC X(2).
           05  LIML-LIMIT-NO              PIC X(12).
           05  LIML-LIABILITY-REF         PIC X(12).
           05  LIML-VESSEL-NAME           PIC X(40).
           05  LIML-REMARKS               PIC X(120).
           05  LIML-APPROVED-FLAG         PIC X.
           05  LIML-LINE-COUNT            PIC S9(9) COMP.
           05  LIML-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIML-CARGO-CLASS           PIC X(4).
           05  LIML-CREATED-TS            PIC X(26).
           05  LIML-SURVEYOR-REF          PIC X(12).
           05  LIML-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIML-PORT-OF-LOADING       PIC X(5).
           05  LIML-FILLER          PIC X(18).
