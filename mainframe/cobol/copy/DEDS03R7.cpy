      * ==================================================================
      * COPYBOOK : DEDS03R7 - GULF STORAGE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDS03R7.
           05  DEDS-REC-TYPE        PIC X(2).
           05  DEDS-DEDUCTIBLE-NO         PIC X(12).
           05  DEDS-STORAGE-REF           PIC X(12).
           05  DEDS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEDS-UPDATED-TS            PIC X(26).
           05  DEDS-COUNTRY-CODE          PIC X(2).
           05  DEDS-CARGO-CLASS           PIC X(4).
           05  DEDS-CANCELLED-FLAG        PIC X.
           05  DEDS-CREATED-BY            PIC X(12).
           05  DEDS-APPROVED-FLAG         PIC X.
           05  DEDS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDS-FILLER          PIC X(35).
