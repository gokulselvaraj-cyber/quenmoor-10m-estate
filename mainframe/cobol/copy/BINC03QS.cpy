      * ==================================================================
      * COPYBOOK : BINC03QS - GULF CARGO BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINC03QS.
           05  BINC-REC-TYPE        PIC X(2).
           05  BINC-BINDER-NO             PIC X(12).
           05  BINC-CARGO-REF             PIC X(12).
           05  BINC-CREATED-TS            PIC X(26).
           05  BINC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BINC-EFFECTIVE-DATE        PIC 9(8).
           05  BINC-EFFECTIVE-DATE-R REDEFINES BINC-EFFECTIVE-DATE.
               10  BINC-YYYY  PIC 9(4).
               10  BINC-MM    PIC 99.
               10  BINC-DD    PIC 99.
           05  BINC-STATUS-CODE           PIC X(3).
           05  BINC-LINE-COUNT            PIC S9(9) COMP.
           05  BINC-UPDATED-TS            PIC X(26).
           05  BINC-LIEN-FLAG             PIC X.
           05  BINC-INSURED-NAME          PIC X(60).
           05  BINC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINC-FILLER          PIC X(20).
