      * ==================================================================
      * COPYBOOK : DOCC01OO - AMER CARGO DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCC01OO.
           05  DOCC-REC-TYPE        PIC X(2).
           05  DOCC-DOCUMENT-NO           PIC X(12).
           05  DOCC-CARGO-REF             PIC X(10).
           05  DOCC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCC-CREATED-BY            PIC X(12).
           05  DOCC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCC-LINE-COUNT            PIC S9(9) COMP.
           05  DOCC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DOCC-APPROVED-FLAG         PIC X.
           05  DOCC-PERIL-CODE            PIC X(4).
           05  DOCC-INSURED-NAME          PIC X(60).
           05  DOCC-LIEN-FLAG             PIC X.
           05  DOCC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DOCC-FILLER          PIC X(16).
