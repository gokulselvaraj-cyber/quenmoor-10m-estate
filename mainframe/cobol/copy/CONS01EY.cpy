      * ==================================================================
      * COPYBOOK : CONS01EY - APAC STORAGE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONS01EY.
           05  CONS-REC-TYPE        PIC X(2).
           05  CONS-CONTAINER-NO          PIC X(12).
           05  CONS-STORAGE-REF           PIC X(10).
           05  CONS-REMARKS               PIC X(120).
           05  CONS-CONTACT-EMAIL         PIC X(80).
           05  CONS-UPDATED-TS            PIC X(26).
           05  CONS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONS-INSURED-NAME          PIC X(60).
           05  CONS-VOYAGE-REF            PIC X(16).
           05  CONS-FILLER          PIC X(26).
