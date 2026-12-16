      * ==================================================================
      * COPYBOOK : PREC06G5 - AMER1CARGO PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREC06G5.
           05  PREC-REC-TYPE        PIC X(2).
           05  PREC-PREMIUM-NO            PIC X(12).
           05  PREC-CARGO-REF             PIC X(12).
           05  PREC-LIEN-FLAG             PIC X.
           05  PREC-UPDATED-TS            PIC X(26).
           05  PREC-QUANTITY              PIC S9(9) COMP.
           05  PREC-CARGO-CLASS           PIC X(4).
           05  PREC-REMARKS               PIC X(120).
           05  PREC-TREATY-REF            PIC X(12).
           05  PREC-PRIORITY              PIC S9(9) COMP.
           05  PREC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PREC-CURRENCY-CODE         PIC X(3).
           05  PREC-LINE-COUNT            PIC S9(9) COMP.
           05  PREC-PORT-OF-LOADING       PIC X(5).
           05  PREC-EFFECTIVE-DATE        PIC 9(8).
           05  PREC-EFFECTIVE-DATE-R REDEFINES PREC-EFFECTIVE-DATE.
               10  PREC-YYYY  PIC 9(4).
               10  PREC-MM    PIC 99.
               10  PREC-DD    PIC 99.
           05  PREC-FILLER          PIC X(21).
