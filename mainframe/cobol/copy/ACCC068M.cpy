      * ==================================================================
      * COPYBOOK : ACCC068M - AMER1CARGO ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCC068M.
           05  ACCC-REC-TYPE        PIC X(2).
           05  ACCC-ACCUMULATION-NO       PIC X(12).
           05  ACCC-CARGO-REF             PIC X(10).
           05  ACCC-PRIORITY              PIC S9(9) COMP.
           05  ACCC-PERIL-CODE            PIC X(4).
           05  ACCC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ACCC-LINE-COUNT            PIC S9(9) COMP.
           05  ACCC-CREATED-BY            PIC X(12).
           05  ACCC-CURRENCY-CODE         PIC X(3).
           05  ACCC-COUNTRY-CODE          PIC X(2).
           05  ACCC-APPROVED-FLAG         PIC X.
           05  ACCC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCC-TREATY-REF            PIC X(12).
           05  ACCC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ACCC-CARGO-CLASS           PIC X(4).
           05  ACCC-FILLER          PIC X(38).
