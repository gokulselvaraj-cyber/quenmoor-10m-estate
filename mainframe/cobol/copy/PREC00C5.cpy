      * ==================================================================
      * COPYBOOK : PREC00C5 - CARGO PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREC00C5.
           05  PREC-REC-TYPE        PIC X(2).
           05  PREC-PREMIUM-NO            PIC X(12).
           05  PREC-CARGO-REF             PIC X(16).
           05  PREC-CREATED-TS            PIC X(26).
           05  PREC-PRIORITY              PIC S9(9) COMP.
           05  PREC-LINE-COUNT            PIC S9(9) COMP.
           05  PREC-PORT-OF-DISCHARGE     PIC X(5).
           05  PREC-QUANTITY              PIC S9(9) COMP.
           05  PREC-SURVEYOR-REF          PIC X(12).
           05  PREC-CONTACT-EMAIL         PIC X(80).
           05  PREC-REMARKS               PIC X(120).
           05  PREC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PREC-FILLER          PIC X(21).
