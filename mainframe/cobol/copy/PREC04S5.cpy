      * ==================================================================
      * COPYBOOK : PREC04S5 - LEVANT CARGO PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREC04S5.
           05  PREC-REC-TYPE        PIC X(2).
           05  PREC-PREMIUM-NO            PIC X(12).
           05  PREC-CARGO-REF             PIC X(10).
           05  PREC-PORT-OF-DISCHARGE     PIC X(5).
           05  PREC-CREATED-TS            PIC X(26).
           05  PREC-PORT-OF-LOADING       PIC X(5).
           05  PREC-VOYAGE-REF            PIC X(16).
           05  PREC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PREC-INSURED-NAME          PIC X(60).
           05  PREC-CREATED-BY            PIC X(12).
           05  PREC-PRIORITY              PIC S9(9) COMP.
           05  PREC-REMARKS               PIC X(120).
           05  PREC-FILLER          PIC X(21).
