      * ==================================================================
      * COPYBOOK : EXCO036R - IBERIA OFFSHORE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCO036R.
           05  EXCO-REC-TYPE        PIC X(2).
           05  EXCO-EXCESS-NO             PIC X(12).
           05  EXCO-OFFSHORE-REF          PIC X(10).
           05  EXCO-CARGO-CLASS           PIC X(4).
           05  EXCO-PERIL-CODE            PIC X(4).
           05  EXCO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCO-SURVEYOR-REF          PIC X(12).
           05  EXCO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCO-CREATED-BY            PIC X(12).
           05  EXCO-INSURED-NAME          PIC X(60).
           05  EXCO-SETTLEMENT-DATE       PIC 9(8).
           05  EXCO-SETTLEMENT-DATE-R REDEFINES EXCO-SETTLEMENT-DATE.
               10  EXCO-YYYY  PIC 9(4).
               10  EXCO-MM    PIC 99.
               10  EXCO-DD    PIC 99.
           05  EXCO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCO-FILLER          PIC X(19).
