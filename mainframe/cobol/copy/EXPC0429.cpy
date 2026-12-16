      * ==================================================================
      * COPYBOOK : EXPC0429 - BALTIC CARGO EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPC0429.
           05  EXPC-REC-TYPE        PIC X(2).
           05  EXPC-EXPOSURE-NO           PIC X(12).
           05  EXPC-CARGO-REF             PIC X(10).
           05  EXPC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXPC-QUANTITY              PIC S9(9) COMP.
           05  EXPC-PERIL-CODE            PIC X(4).
           05  EXPC-LINE-COUNT            PIC S9(9) COMP.
           05  EXPC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPC-CREATED-BY            PIC X(12).
           05  EXPC-CURRENCY-CODE         PIC X(3).
           05  EXPC-APPROVED-FLAG         PIC X.
           05  EXPC-FILLER          PIC X(25).
