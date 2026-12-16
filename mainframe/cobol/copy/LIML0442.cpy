      * ==================================================================
      * COPYBOOK : LIML0442 - BALTIC LIABILITY LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIML0442.
           05  LIML-REC-TYPE        PIC X(2).
           05  LIML-LIMIT-NO              PIC X(12).
           05  LIML-LIABILITY-REF         PIC X(12).
           05  LIML-VOYAGE-REF            PIC X(16).
           05  LIML-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIML-PORT-OF-LOADING       PIC X(5).
           05  LIML-EXPIRY-DATE           PIC 9(8).
           05  LIML-EXPIRY-DATE-R REDEFINES LIML-EXPIRY-DATE.
               10  LIML-YYYY  PIC 9(4).
               10  LIML-MM    PIC 99.
               10  LIML-DD    PIC 99.
           05  LIML-PORT-OF-DISCHARGE     PIC X(5).
           05  LIML-STATUS-CODE           PIC X(3).
           05  LIML-CREATED-BY            PIC X(12).
           05  LIML-CONTACT-EMAIL         PIC X(80).
           05  LIML-REMARKS               PIC X(120).
           05  LIML-APPROVED-FLAG         PIC X.
           05  LIML-FILLER          PIC X(18).
