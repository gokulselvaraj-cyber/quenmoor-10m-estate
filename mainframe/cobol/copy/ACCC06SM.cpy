      * ==================================================================
      * COPYBOOK : ACCC06SM - NORDIC1CARGO ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCC06SM.
           05  ACCC-REC-TYPE        PIC X(2).
           05  ACCC-ACCUMULATION-NO       PIC X(12).
           05  ACCC-CARGO-REF             PIC X(12).
           05  ACCC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ACCC-CURRENCY-CODE         PIC X(3).
           05  ACCC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ACCC-QUANTITY              PIC S9(9) COMP.
           05  ACCC-APPROVED-FLAG         PIC X.
           05  ACCC-INSURED-NAME          PIC X(60).
           05  ACCC-CARGO-CLASS           PIC X(4).
           05  ACCC-PERIL-CODE            PIC X(4).
           05  ACCC-FILLER          PIC X(38).
