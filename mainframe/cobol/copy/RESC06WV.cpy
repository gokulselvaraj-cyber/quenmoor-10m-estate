      * ==================================================================
      * COPYBOOK : RESC06WV - NORDIC1CARGO RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESC06WV.
           05  RESC-REC-TYPE        PIC X(2).
           05  RESC-RESERVE-NO            PIC X(12).
           05  RESC-CARGO-REF             PIC X(12).
           05  RESC-LIEN-FLAG             PIC X.
           05  RESC-CURRENCY-CODE         PIC X(3).
           05  RESC-BROKER-REF            PIC X(14).
           05  RESC-REMARKS               PIC X(120).
           05  RESC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RESC-PRIORITY              PIC S9(9) COMP.
           05  RESC-APPROVED-FLAG         PIC X.
           05  RESC-EFFECTIVE-DATE        PIC 9(8).
           05  RESC-EFFECTIVE-DATE-R REDEFINES RESC-EFFECTIVE-DATE.
               10  RESC-YYYY  PIC 9(4).
               10  RESC-MM    PIC 99.
               10  RESC-DD    PIC 99.
           05  RESC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RESC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RESC-FILLER          PIC X(23).
