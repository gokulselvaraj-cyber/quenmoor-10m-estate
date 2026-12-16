      * ==================================================================
      * COPYBOOK : RENB007T - BROKER RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENB007T.
           05  RENB-REC-TYPE        PIC X(2).
           05  RENB-RENEWAL-NO            PIC X(12).
           05  RENB-BROKER-REF            PIC X(12).
           05  RENB-COUNTRY-CODE          PIC X(2).
           05  RENB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RENB-PERIL-CODE            PIC X(4).
           05  RENB-REMARKS               PIC X(120).
           05  RENB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RENB-UPDATED-TS            PIC X(26).
           05  RENB-EXPIRY-DATE           PIC 9(8).
           05  RENB-EXPIRY-DATE-R REDEFINES RENB-EXPIRY-DATE.
               10  RENB-YYYY  PIC 9(4).
               10  RENB-MM    PIC 99.
               10  RENB-DD    PIC 99.
           05  RENB-APPROVED-FLAG         PIC X.
           05  RENB-CREATED-BY            PIC X(12).
           05  RENB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RENB-FILLER          PIC X(33).
