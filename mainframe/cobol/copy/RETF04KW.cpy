      * ==================================================================
      * COPYBOOK : RETF04KW - LEVANT FLEET RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETF04KW.
           05  RETF-REC-TYPE        PIC X(2).
           05  RETF-RETROCESSION-NO       PIC X(12).
           05  RETF-FLEET-REF             PIC X(16).
           05  RETF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RETF-SURVEYOR-REF          PIC X(12).
           05  RETF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RETF-CARGO-CLASS           PIC X(4).
           05  RETF-INSURED-NAME          PIC X(60).
           05  RETF-SETTLEMENT-DATE       PIC 9(8).
           05  RETF-SETTLEMENT-DATE-R REDEFINES RETF-SETTLEMENT-DATE.
               10  RETF-YYYY  PIC 9(4).
               10  RETF-MM    PIC 99.
               10  RETF-DD    PIC 99.
           05  RETF-LINE-COUNT            PIC S9(9) COMP.
           05  RETF-CURRENCY-CODE         PIC X(3).
           05  RETF-FILLER          PIC X(24).
