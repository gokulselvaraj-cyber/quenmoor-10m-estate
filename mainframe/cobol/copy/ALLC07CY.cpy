      * ==================================================================
      * COPYBOOK : ALLC07CY - IBERIA1CARGO ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLC07CY.
           05  ALLC-REC-TYPE        PIC X(2).
           05  ALLC-ALLOCATION-NO         PIC X(12).
           05  ALLC-CARGO-REF             PIC X(10).
           05  ALLC-PERIL-CODE            PIC X(4).
           05  ALLC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ALLC-CREATED-BY            PIC X(12).
           05  ALLC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ALLC-LIEN-FLAG             PIC X.
           05  ALLC-APPROVED-FLAG         PIC X.
           05  ALLC-SETTLEMENT-DATE       PIC 9(8).
           05  ALLC-SETTLEMENT-DATE-R REDEFINES ALLC-SETTLEMENT-DATE.
               10  ALLC-YYYY  PIC 9(4).
               10  ALLC-MM    PIC 99.
               10  ALLC-DD    PIC 99.
           05  ALLC-PRIORITY              PIC S9(9) COMP.
           05  ALLC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ALLC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLC-LINE-COUNT            PIC S9(9) COMP.
           05  ALLC-REMARKS               PIC X(120).
           05  ALLC-FILLER          PIC X(26).
