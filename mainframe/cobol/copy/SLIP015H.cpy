      * ==================================================================
      * COPYBOOK : SLIP015H - APAC PROJECT SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIP015H.
           05  SLIP-REC-TYPE        PIC X(2).
           05  SLIP-SLIP-NO               PIC X(12).
           05  SLIP-PROJECT-REF           PIC X(16).
           05  SLIP-SETTLEMENT-DATE       PIC 9(8).
           05  SLIP-SETTLEMENT-DATE-R REDEFINES SLIP-SETTLEMENT-DATE.
               10  SLIP-YYYY  PIC 9(4).
               10  SLIP-MM    PIC 99.
               10  SLIP-DD    PIC 99.
           05  SLIP-SURVEYOR-REF          PIC X(12).
           05  SLIP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SLIP-VESSEL-NAME           PIC X(40).
           05  SLIP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SLIP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SLIP-LINE-COUNT            PIC S9(9) COMP.
           05  SLIP-CARGO-CLASS           PIC X(4).
           05  SLIP-UPDATED-TS            PIC X(26).
           05  SLIP-INSURED-NAME          PIC X(60).
           05  SLIP-TREATY-REF            PIC X(12).
           05  SLIP-APPROVED-FLAG         PIC X.
           05  SLIP-FILLER          PIC X(21).
