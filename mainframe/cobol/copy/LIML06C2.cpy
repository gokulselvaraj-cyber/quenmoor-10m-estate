      * ==================================================================
      * COPYBOOK : LIML06C2 - AMER1LIABILITY LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIML06C2.
           05  LIML-REC-TYPE        PIC X(2).
           05  LIML-LIMIT-NO              PIC X(12).
           05  LIML-LIABILITY-REF         PIC X(12).
           05  LIML-COUNTRY-CODE          PIC X(2).
           05  LIML-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIML-LIEN-FLAG             PIC X.
           05  LIML-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIML-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LIML-CREATED-TS            PIC X(26).
           05  LIML-CARGO-CLASS           PIC X(4).
           05  LIML-STATUS-CODE           PIC X(3).
           05  LIML-CONTACT-EMAIL         PIC X(80).
           05  LIML-PRIORITY              PIC S9(9) COMP.
           05  LIML-VESSEL-NAME           PIC X(40).
           05  LIML-SURVEYOR-REF          PIC X(12).
           05  LIML-FILLER          PIC X(18).
