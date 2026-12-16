      * ==================================================================
      * COPYBOOK : PREC0205 - AMER CARGO PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREC0205.
           05  PREC-REC-TYPE        PIC X(2).
           05  PREC-PREMIUM-NO            PIC X(12).
           05  PREC-CARGO-REF             PIC X(12).
           05  PREC-LINE-COUNT            PIC S9(9) COMP.
           05  PREC-PERIL-CODE            PIC X(4).
           05  PREC-CREATED-TS            PIC X(26).
           05  PREC-SURVEYOR-REF          PIC X(12).
           05  PREC-BROKER-REF            PIC X(14).
           05  PREC-PRIORITY              PIC S9(9) COMP.
           05  PREC-INSURED-NAME          PIC X(60).
           05  PREC-FILLER          PIC X(21).
