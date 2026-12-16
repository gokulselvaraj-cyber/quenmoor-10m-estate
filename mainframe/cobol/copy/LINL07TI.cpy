      * ==================================================================
      * COPYBOOK : LINL07TI - GULF1LIABILITY LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINL07TI.
           05  LINL-REC-TYPE        PIC X(2).
           05  LINL-LINESLIP-NO           PIC X(12).
           05  LINL-LIABILITY-REF         PIC X(10).
           05  LINL-CANCELLED-FLAG        PIC X.
           05  LINL-LINE-COUNT            PIC S9(9) COMP.
           05  LINL-SETTLEMENT-DATE       PIC 9(8).
           05  LINL-SETTLEMENT-DATE-R REDEFINES LINL-SETTLEMENT-DATE.
               10  LINL-YYYY  PIC 9(4).
               10  LINL-MM    PIC 99.
               10  LINL-DD    PIC 99.
           05  LINL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LINL-VOYAGE-REF            PIC X(16).
           05  LINL-CARGO-CLASS           PIC X(4).
           05  LINL-REMARKS               PIC X(120).
           05  LINL-LIEN-FLAG             PIC X.
           05  LINL-EFFECTIVE-DATE        PIC 9(8).
           05  LINL-EFFECTIVE-DATE-R REDEFINES LINL-EFFECTIVE-DATE.
               10  LINL-YYYY  PIC 9(4).
               10  LINL-MM    PIC 99.
               10  LINL-DD    PIC 99.
           05  LINL-CURRENCY-CODE         PIC X(3).
           05  LINL-FILLER          PIC X(22).
