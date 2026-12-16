      * ==================================================================
      * COPYBOOK : CURO03Q3 - GULF OFFSHORE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURO03Q3.
           05  CURO-REC-TYPE        PIC X(2).
           05  CURO-CURRENCY-NO           PIC X(12).
           05  CURO-OFFSHORE-REF          PIC X(10).
           05  CURO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CURO-BROKER-REF            PIC X(14).
           05  CURO-STATUS-CODE           PIC X(3).
           05  CURO-REMARKS               PIC X(120).
           05  CURO-CANCELLED-FLAG        PIC X.
           05  CURO-CONTACT-EMAIL         PIC X(80).
           05  CURO-INSURED-NAME          PIC X(60).
           05  CURO-COUNTRY-CODE          PIC X(2).
           05  CURO-FILLER          PIC X(19).
