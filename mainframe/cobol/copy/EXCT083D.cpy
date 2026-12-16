      * ==================================================================
      * COPYBOOK : EXCT083D - GULF1TRANSIT EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCT083D.
           05  EXCT-REC-TYPE        PIC X(2).
           05  EXCT-EXCLUSION-NO          PIC X(12).
           05  EXCT-TRANSIT-REF           PIC X(12).
           05  EXCT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCT-PRIORITY              PIC S9(9) COMP.
           05  EXCT-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCT-CREATED-BY            PIC X(12).
           05  EXCT-CARGO-CLASS           PIC X(4).
           05  EXCT-SETTLEMENT-DATE       PIC 9(8).
           05  EXCT-SETTLEMENT-DATE-R REDEFINES EXCT-SETTLEMENT-DATE.
               10  EXCT-YYYY  PIC 9(4).
               10  EXCT-MM    PIC 99.
               10  EXCT-DD    PIC 99.
           05  EXCT-REMARKS               PIC X(120).
           05  EXCT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCT-SURVEYOR-REF          PIC X(12).
           05  EXCT-FILLER          PIC X(17).
