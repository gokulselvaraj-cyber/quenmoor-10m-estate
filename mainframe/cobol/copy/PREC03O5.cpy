      * ==================================================================
      * COPYBOOK : PREC03O5 - GULF CARGO PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREC03O5.
           05  PREC-REC-TYPE        PIC X(2).
           05  PREC-PREMIUM-NO            PIC X(12).
           05  PREC-CARGO-REF             PIC X(12).
           05  PREC-VOYAGE-REF            PIC X(16).
           05  PREC-LINE-COUNT            PIC S9(9) COMP.
           05  PREC-SURVEYOR-REF          PIC X(12).
           05  PREC-EXPIRY-DATE           PIC 9(8).
           05  PREC-EXPIRY-DATE-R REDEFINES PREC-EXPIRY-DATE.
               10  PREC-YYYY  PIC 9(4).
               10  PREC-MM    PIC 99.
               10  PREC-DD    PIC 99.
           05  PREC-CREATED-BY            PIC X(12).
           05  PREC-REMARKS               PIC X(120).
           05  PREC-CONTACT-EMAIL         PIC X(80).
           05  PREC-FILLER          PIC X(21).
