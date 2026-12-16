      * ==================================================================
      * COPYBOOK : CLAB04LU - LEVANT BROKER CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAB04LU.
           05  CLAB-REC-TYPE        PIC X(2).
           05  CLAB-CLAUSE-NO             PIC X(12).
           05  CLAB-BROKER-REF            PIC X(16).
           05  CLAB-UPDATED-TS            PIC X(26).
           05  CLAB-REMARKS               PIC X(120).
           05  CLAB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAB-COUNTRY-CODE          PIC X(2).
           05  CLAB-QUANTITY              PIC S9(9) COMP.
           05  CLAB-CREATED-BY            PIC X(12).
           05  CLAB-CURRENCY-CODE         PIC X(3).
           05  CLAB-FILLER          PIC X(34).
