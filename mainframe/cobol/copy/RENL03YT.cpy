      * ==================================================================
      * COPYBOOK : RENL03YT - BALTIC LIABILITY RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENL03YT.
           05  RENL-REC-TYPE        PIC X(2).
           05  RENL-RENEWAL-NO            PIC X(12).
           05  RENL-LIABILITY-REF         PIC X(10).
           05  RENL-UPDATED-TS            PIC X(26).
           05  RENL-PORT-OF-DISCHARGE     PIC X(5).
           05  RENL-INSURED-NAME          PIC X(60).
           05  RENL-CONTACT-EMAIL         PIC X(80).
           05  RENL-PERIL-CODE            PIC X(4).
           05  RENL-APPROVED-FLAG         PIC X.
           05  RENL-CREATED-BY            PIC X(12).
           05  RENL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RENL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RENL-REMARKS               PIC X(120).
           05  RENL-FILLER          PIC X(21).
