      * ==================================================================
      * COPYBOOK : LIML00S2 - EMEA LIABILITY LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIML00S2.
           05  LIML-REC-TYPE        PIC X(2).
           05  LIML-LIMIT-NO              PIC X(12).
           05  LIML-LIABILITY-REF         PIC X(12).
           05  LIML-LINE-COUNT            PIC S9(9) COMP.
           05  LIML-EXPIRY-DATE           PIC 9(8).
           05  LIML-EXPIRY-DATE-R REDEFINES LIML-EXPIRY-DATE.
               10  LIML-YYYY  PIC 9(4).
               10  LIML-MM    PIC 99.
               10  LIML-DD    PIC 99.
           05  LIML-LIEN-FLAG             PIC X.
           05  LIML-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LIML-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LIML-SURVEYOR-REF          PIC X(12).
           05  LIML-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIML-FILLER          PIC X(18).
