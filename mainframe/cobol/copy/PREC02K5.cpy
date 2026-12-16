      * ==================================================================
      * COPYBOOK : PREC02K5 - NORDIC CARGO PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREC02K5.
           05  PREC-REC-TYPE        PIC X(2).
           05  PREC-PREMIUM-NO            PIC X(12).
           05  PREC-CARGO-REF             PIC X(16).
           05  PREC-TREATY-REF            PIC X(12).
           05  PREC-LINE-COUNT            PIC S9(9) COMP.
           05  PREC-REMARKS               PIC X(120).
           05  PREC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PREC-CURRENCY-CODE         PIC X(3).
           05  PREC-CREATED-TS            PIC X(26).
           05  PREC-CANCELLED-FLAG        PIC X.
           05  PREC-FILLER          PIC X(21).
