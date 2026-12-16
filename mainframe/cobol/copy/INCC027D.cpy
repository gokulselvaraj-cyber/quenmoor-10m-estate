      * ==================================================================
      * COPYBOOK : INCC027D - AMER CARGO INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCC027D.
           05  INCC-REC-TYPE        PIC X(2).
           05  INCC-INCIDENT-NO           PIC X(12).
           05  INCC-CARGO-REF             PIC X(10).
           05  INCC-PERIL-CODE            PIC X(4).
           05  INCC-LINE-COUNT            PIC S9(9) COMP.
           05  INCC-QUANTITY              PIC S9(9) COMP.
           05  INCC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCC-EFFECTIVE-DATE        PIC 9(8).
           05  INCC-EFFECTIVE-DATE-R REDEFINES INCC-EFFECTIVE-DATE.
               10  INCC-YYYY  PIC 9(4).
               10  INCC-MM    PIC 99.
               10  INCC-DD    PIC 99.
           05  INCC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCC-CURRENCY-CODE         PIC X(3).
           05  INCC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INCC-VOYAGE-REF            PIC X(16).
           05  INCC-FILLER          PIC X(17).
