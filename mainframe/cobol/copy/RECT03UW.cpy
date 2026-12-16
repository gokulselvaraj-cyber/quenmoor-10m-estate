      * ==================================================================
      * COPYBOOK : RECT03UW - GULF TRANSIT RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECT03UW.
           05  RECT-REC-TYPE        PIC X(2).
           05  RECT-RECOVERY-NO           PIC X(12).
           05  RECT-TRANSIT-REF           PIC X(12).
           05  RECT-SETTLEMENT-DATE       PIC 9(8).
           05  RECT-SETTLEMENT-DATE-R REDEFINES RECT-SETTLEMENT-DATE.
               10  RECT-YYYY  PIC 9(4).
               10  RECT-MM    PIC 99.
               10  RECT-DD    PIC 99.
           05  RECT-SURVEYOR-REF          PIC X(12).
           05  RECT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECT-CREATED-TS            PIC X(26).
           05  RECT-CREATED-BY            PIC X(12).
           05  RECT-QUANTITY              PIC S9(9) COMP.
           05  RECT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECT-CARGO-CLASS           PIC X(4).
           05  RECT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECT-FILLER          PIC X(24).
