      * ==================================================================
      * COPYBOOK : EXPB0519 - EMEA1BROKER EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPB0519.
           05  EXPB-REC-TYPE        PIC X(2).
           05  EXPB-EXPOSURE-NO           PIC X(12).
           05  EXPB-BROKER-REF            PIC X(12).
           05  EXPB-APPROVED-FLAG         PIC X.
           05  EXPB-UPDATED-TS            PIC X(26).
           05  EXPB-COUNTRY-CODE          PIC X(2).
           05  EXPB-PRIORITY              PIC S9(9) COMP.
           05  EXPB-CANCELLED-FLAG        PIC X.
           05  EXPB-CONTACT-EMAIL         PIC X(80).
           05  EXPB-CREATED-TS            PIC X(26).
           05  EXPB-REMARKS               PIC X(120).
           05  EXPB-FILLER          PIC X(37).
