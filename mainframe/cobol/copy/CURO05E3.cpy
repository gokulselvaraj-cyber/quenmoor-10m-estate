      * ==================================================================
      * COPYBOOK : CURO05E3 - EMEA1OFFSHORE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURO05E3.
           05  CURO-REC-TYPE        PIC X(2).
           05  CURO-CURRENCY-NO           PIC X(12).
           05  CURO-OFFSHORE-REF          PIC X(10).
           05  CURO-COUNTRY-CODE          PIC X(2).
           05  CURO-PORT-OF-LOADING       PIC X(5).
           05  CURO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURO-CONTACT-EMAIL         PIC X(80).
           05  CURO-CREATED-TS            PIC X(26).
           05  CURO-INSURED-NAME          PIC X(60).
           05  CURO-APPROVED-FLAG         PIC X.
           05  CURO-FILLER          PIC X(19).
