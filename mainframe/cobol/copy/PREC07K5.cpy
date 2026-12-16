      * ==================================================================
      * COPYBOOK : PREC07K5 - IBERIA1CARGO PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREC07K5.
           05  PREC-REC-TYPE        PIC X(2).
           05  PREC-PREMIUM-NO            PIC X(12).
           05  PREC-CARGO-REF             PIC X(16).
           05  PREC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PREC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PREC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PREC-INSURED-NAME          PIC X(60).
           05  PREC-TREATY-REF            PIC X(12).
           05  PREC-SURVEYOR-REF          PIC X(12).
           05  PREC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREC-LINE-COUNT            PIC S9(9) COMP.
           05  PREC-EXPIRY-DATE           PIC 9(8).
           05  PREC-EXPIRY-DATE-R REDEFINES PREC-EXPIRY-DATE.
               10  PREC-YYYY  PIC 9(4).
               10  PREC-MM    PIC 99.
               10  PREC-DD    PIC 99.
           05  PREC-FILLER          PIC X(21).
