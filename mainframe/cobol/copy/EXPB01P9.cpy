      * ==================================================================
      * COPYBOOK : EXPB01P9 - AMER BROKER EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPB01P9.
           05  EXPB-REC-TYPE        PIC X(2).
           05  EXPB-EXPOSURE-NO           PIC X(12).
           05  EXPB-BROKER-REF            PIC X(12).
           05  EXPB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXPB-TREATY-REF            PIC X(12).
           05  EXPB-UPDATED-TS            PIC X(26).
           05  EXPB-REMARKS               PIC X(120).
           05  EXPB-INSURED-NAME          PIC X(60).
           05  EXPB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXPB-CREATED-TS            PIC X(26).
           05  EXPB-CREATED-BY            PIC X(12).
           05  EXPB-CURRENCY-CODE         PIC X(3).
           05  EXPB-LIEN-FLAG             PIC X.
           05  EXPB-FILLER          PIC X(37).
