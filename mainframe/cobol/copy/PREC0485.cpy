      * ==================================================================
      * COPYBOOK : PREC0485 - BALTIC CARGO PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREC0485.
           05  PREC-REC-TYPE        PIC X(2).
           05  PREC-PREMIUM-NO            PIC X(12).
           05  PREC-CARGO-REF             PIC X(10).
           05  PREC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PREC-CANCELLED-FLAG        PIC X.
           05  PREC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PREC-SURVEYOR-REF          PIC X(12).
           05  PREC-CREATED-BY            PIC X(12).
           05  PREC-PRIORITY              PIC S9(9) COMP.
           05  PREC-PORT-OF-LOADING       PIC X(5).
           05  PREC-FILLER          PIC X(21).
