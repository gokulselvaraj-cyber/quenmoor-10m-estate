      * ==================================================================
      * COPYBOOK : EXCC024F - AMER CARGO EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCC024F.
           05  EXCC-REC-TYPE        PIC X(2).
           05  EXCC-EXCESS-NO             PIC X(12).
           05  EXCC-CARGO-REF             PIC X(12).
           05  EXCC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCC-LIEN-FLAG             PIC X.
           05  EXCC-STATUS-CODE           PIC X(3).
           05  EXCC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCC-QUANTITY              PIC S9(9) COMP.
           05  EXCC-REMARKS               PIC X(120).
           05  EXCC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCC-PERIL-CODE            PIC X(4).
           05  EXCC-LINE-COUNT            PIC S9(9) COMP.
           05  EXCC-APPROVED-FLAG         PIC X.
           05  EXCC-VOYAGE-REF            PIC X(16).
           05  EXCC-FILLER          PIC X(31).
