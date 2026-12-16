      * ==================================================================
      * COPYBOOK : CESM0717 - NORDIC1MARINE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESM0717.
           05  CESM-REC-TYPE        PIC X(2).
           05  CESM-CESSION-NO            PIC X(12).
           05  CESM-MARINE-REF            PIC X(16).
           05  CESM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CESM-EXPIRY-DATE           PIC 9(8).
           05  CESM-EXPIRY-DATE-R REDEFINES CESM-EXPIRY-DATE.
               10  CESM-YYYY  PIC 9(4).
               10  CESM-MM    PIC 99.
               10  CESM-DD    PIC 99.
           05  CESM-CARGO-CLASS           PIC X(4).
           05  CESM-CREATED-BY            PIC X(12).
           05  CESM-QUANTITY              PIC S9(9) COMP.
           05  CESM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CESM-UPDATED-TS            PIC X(26).
           05  CESM-FILLER          PIC X(35).
