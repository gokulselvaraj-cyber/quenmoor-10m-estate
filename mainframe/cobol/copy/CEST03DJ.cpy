      * ==================================================================
      * COPYBOOK : CEST03DJ - GULF TRANSIT CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CEST03DJ.
           05  CEST-REC-TYPE        PIC X(2).
           05  CEST-CESSION-NO            PIC X(12).
           05  CEST-TRANSIT-REF           PIC X(10).
           05  CEST-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CEST-REMARKS               PIC X(120).
           05  CEST-BROKER-REF            PIC X(14).
           05  CEST-UPDATED-TS            PIC X(26).
           05  CEST-EXPIRY-DATE           PIC 9(8).
           05  CEST-EXPIRY-DATE-R REDEFINES CEST-EXPIRY-DATE.
               10  CEST-YYYY  PIC 9(4).
               10  CEST-MM    PIC 99.
               10  CEST-DD    PIC 99.
           05  CEST-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CEST-CREATED-TS            PIC X(26).
           05  CEST-FILLER          PIC X(23).
