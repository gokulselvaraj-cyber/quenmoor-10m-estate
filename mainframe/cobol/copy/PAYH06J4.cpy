      * ==================================================================
      * COPYBOOK : PAYH06J4 - AMER1HULL PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYH06J4.
           05  PAYH-REC-TYPE        PIC X(2).
           05  PAYH-PAYMENT-NO            PIC X(12).
           05  PAYH-HULL-REF              PIC X(10).
           05  PAYH-PORT-OF-LOADING       PIC X(5).
           05  PAYH-COUNTRY-CODE          PIC X(2).
           05  PAYH-PORT-OF-DISCHARGE     PIC X(5).
           05  PAYH-CREATED-BY            PIC X(12).
           05  PAYH-CREATED-TS            PIC X(26).
           05  PAYH-CANCELLED-FLAG        PIC X.
           05  PAYH-APPROVED-FLAG         PIC X.
           05  PAYH-FILLER          PIC X(32).
