      * ==================================================================
      * COPYBOOK : CLAR01S6 - AMER REINSURANCE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAR01S6.
           05  CLAR-REC-TYPE        PIC X(2).
           05  CLAR-CLAUSE-NO             PIC X(12).
           05  CLAR-REINSURANCE-REF       PIC X(10).
           05  CLAR-INSURED-NAME          PIC X(60).
           05  CLAR-APPROVED-FLAG         PIC X.
           05  CLAR-COUNTRY-CODE          PIC X(2).
           05  CLAR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAR-CREATED-BY            PIC X(12).
           05  CLAR-QUANTITY              PIC S9(9) COMP.
           05  CLAR-UPDATED-TS            PIC X(26).
           05  CLAR-CURRENCY-CODE         PIC X(3).
           05  CLAR-FILLER          PIC X(22).
