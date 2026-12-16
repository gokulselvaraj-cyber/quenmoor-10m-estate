      * ==================================================================
      * COPYBOOK : PREC0705 - NORDIC1CARGO PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREC0705.
           05  PREC-REC-TYPE        PIC X(2).
           05  PREC-PREMIUM-NO            PIC X(12).
           05  PREC-CARGO-REF             PIC X(16).
           05  PREC-QUANTITY              PIC S9(9) COMP.
           05  PREC-CONTACT-EMAIL         PIC X(80).
           05  PREC-CURRENCY-CODE         PIC X(3).
           05  PREC-COUNTRY-CODE          PIC X(2).
           05  PREC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PREC-CANCELLED-FLAG        PIC X.
           05  PREC-CREATED-BY            PIC X(12).
           05  PREC-LINE-COUNT            PIC S9(9) COMP.
           05  PREC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREC-STATUS-CODE           PIC X(3).
           05  PREC-FILLER          PIC X(21).
