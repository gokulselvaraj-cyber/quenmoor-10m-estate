      * ==================================================================
      * COPYBOOK : CESM05X7 - APAC1MARINE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESM05X7.
           05  CESM-REC-TYPE        PIC X(2).
           05  CESM-CESSION-NO            PIC X(12).
           05  CESM-MARINE-REF            PIC X(12).
           05  CESM-REMARKS               PIC X(120).
           05  CESM-STATUS-CODE           PIC X(3).
           05  CESM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESM-SURVEYOR-REF          PIC X(12).
           05  CESM-VESSEL-NAME           PIC X(40).
           05  CESM-SETTLEMENT-DATE       PIC 9(8).
           05  CESM-SETTLEMENT-DATE-R REDEFINES CESM-SETTLEMENT-DATE.
               10  CESM-YYYY  PIC 9(4).
               10  CESM-MM    PIC 99.
               10  CESM-DD    PIC 99.
           05  CESM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CESM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CESM-FILLER          PIC X(35).
