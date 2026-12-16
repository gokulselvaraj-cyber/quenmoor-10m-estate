      * ==================================================================
      * COPYBOOK : SETO022F - AMER OFFSHORE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETO022F.
           05  SETO-REC-TYPE        PIC X(2).
           05  SETO-SETTLEMENT-NO         PIC X(12).
           05  SETO-OFFSHORE-REF          PIC X(10).
           05  SETO-CURRENCY-CODE         PIC X(3).
           05  SETO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SETO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETO-CARGO-CLASS           PIC X(4).
           05  SETO-APPROVED-FLAG         PIC X.
           05  SETO-EFFECTIVE-DATE        PIC 9(8).
           05  SETO-EFFECTIVE-DATE-R REDEFINES SETO-EFFECTIVE-DATE.
               10  SETO-YYYY  PIC 9(4).
               10  SETO-MM    PIC 99.
               10  SETO-DD    PIC 99.
           05  SETO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SETO-LIEN-FLAG             PIC X.
           05  SETO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SETO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETO-FILLER          PIC X(31).
