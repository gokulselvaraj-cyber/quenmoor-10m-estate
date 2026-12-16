      * ==================================================================
      * COPYBOOK : PAYP04HS - LEVANT PROJECT PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYP04HS.
           05  PAYP-REC-TYPE        PIC X(2).
           05  PAYP-PAYMENT-NO            PIC X(12).
           05  PAYP-PROJECT-REF           PIC X(12).
           05  PAYP-APPROVED-FLAG         PIC X.
           05  PAYP-PERIL-CODE            PIC X(4).
           05  PAYP-CREATED-TS            PIC X(26).
           05  PAYP-QUANTITY              PIC S9(9) COMP.
           05  PAYP-EXPIRY-DATE           PIC 9(8).
           05  PAYP-EXPIRY-DATE-R REDEFINES PAYP-EXPIRY-DATE.
               10  PAYP-YYYY  PIC 9(4).
               10  PAYP-MM    PIC 99.
               10  PAYP-DD    PIC 99.
           05  PAYP-PRIORITY              PIC S9(9) COMP.
           05  PAYP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PAYP-BROKER-REF            PIC X(14).
           05  PAYP-INSURED-NAME          PIC X(60).
           05  PAYP-STATUS-CODE           PIC X(3).
           05  PAYP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYP-UPDATED-TS            PIC X(26).
           05  PAYP-FILLER          PIC X(32).
