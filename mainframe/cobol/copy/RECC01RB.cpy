      * ==================================================================
      * COPYBOOK : RECC01RB - AMER CARGO RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECC01RB.
           05  RECC-REC-TYPE        PIC X(2).
           05  RECC-RECONCILIATION-NO     PIC X(12).
           05  RECC-CARGO-REF             PIC X(12).
           05  RECC-CARGO-CLASS           PIC X(4).
           05  RECC-CREATED-TS            PIC X(26).
           05  RECC-CANCELLED-FLAG        PIC X.
           05  RECC-UPDATED-TS            PIC X(26).
           05  RECC-SURVEYOR-REF          PIC X(12).
           05  RECC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECC-EFFECTIVE-DATE        PIC 9(8).
           05  RECC-EFFECTIVE-DATE-R REDEFINES RECC-EFFECTIVE-DATE.
               10  RECC-YYYY  PIC 9(4).
               10  RECC-MM    PIC 99.
               10  RECC-DD    PIC 99.
           05  RECC-BROKER-REF            PIC X(14).
           05  RECC-FILLER          PIC X(39).
