      * ==================================================================
      * COPYBOOK : PAYH01J4 - APAC HULL PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYH01J4.
           05  PAYH-REC-TYPE        PIC X(2).
           05  PAYH-PAYMENT-NO            PIC X(12).
           05  PAYH-HULL-REF              PIC X(12).
           05  PAYH-LIEN-FLAG             PIC X.
           05  PAYH-CANCELLED-FLAG        PIC X.
           05  PAYH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PAYH-UPDATED-TS            PIC X(26).
           05  PAYH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PAYH-COUNTRY-CODE          PIC X(2).
           05  PAYH-APPROVED-FLAG         PIC X.
           05  PAYH-PRIORITY              PIC S9(9) COMP.
           05  PAYH-FILLER          PIC X(32).
