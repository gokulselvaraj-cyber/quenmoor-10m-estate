      * ==================================================================
      * COPYBOOK : CESM07L7 - IBERIA1MARINE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESM07L7.
           05  CESM-REC-TYPE        PIC X(2).
           05  CESM-CESSION-NO            PIC X(12).
           05  CESM-MARINE-REF            PIC X(12).
           05  CESM-QUANTITY              PIC S9(9) COMP.
           05  CESM-CARGO-CLASS           PIC X(4).
           05  CESM-EFFECTIVE-DATE        PIC 9(8).
           05  CESM-EFFECTIVE-DATE-R REDEFINES CESM-EFFECTIVE-DATE.
               10  CESM-YYYY  PIC 9(4).
               10  CESM-MM    PIC 99.
               10  CESM-DD    PIC 99.
           05  CESM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESM-SETTLEMENT-DATE       PIC 9(8).
           05  CESM-SETTLEMENT-DATE-R REDEFINES CESM-SETTLEMENT-DATE.
               10  CESM-YYYY  PIC 9(4).
               10  CESM-MM    PIC 99.
               10  CESM-DD    PIC 99.
           05  CESM-CONTACT-EMAIL         PIC X(80).
           05  CESM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CESM-INSURED-NAME          PIC X(60).
           05  CESM-FILLER          PIC X(35).
