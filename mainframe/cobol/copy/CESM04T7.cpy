      * ==================================================================
      * COPYBOOK : CESM04T7 - LEVANT MARINE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESM04T7.
           05  CESM-REC-TYPE        PIC X(2).
           05  CESM-CESSION-NO            PIC X(12).
           05  CESM-MARINE-REF            PIC X(10).
           05  CESM-SETTLEMENT-DATE       PIC 9(8).
           05  CESM-SETTLEMENT-DATE-R REDEFINES CESM-SETTLEMENT-DATE.
               10  CESM-YYYY  PIC 9(4).
               10  CESM-MM    PIC 99.
               10  CESM-DD    PIC 99.
           05  CESM-SURVEYOR-REF          PIC X(12).
           05  CESM-INSURED-NAME          PIC X(60).
           05  CESM-REMARKS               PIC X(120).
           05  CESM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CESM-LINE-COUNT            PIC S9(9) COMP.
           05  CESM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESM-EXPIRY-DATE           PIC 9(8).
           05  CESM-EXPIRY-DATE-R REDEFINES CESM-EXPIRY-DATE.
               10  CESM-YYYY  PIC 9(4).
               10  CESM-MM    PIC 99.
               10  CESM-DD    PIC 99.
           05  CESM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CESM-FILLER          PIC X(35).
