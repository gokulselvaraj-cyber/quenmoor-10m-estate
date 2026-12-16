      * ==================================================================
      * COPYBOOK : ACCC01SM - AMER CARGO ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCC01SM.
           05  ACCC-REC-TYPE        PIC X(2).
           05  ACCC-ACCUMULATION-NO       PIC X(12).
           05  ACCC-CARGO-REF             PIC X(16).
           05  ACCC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCC-LIEN-FLAG             PIC X.
           05  ACCC-INSURED-NAME          PIC X(60).
           05  ACCC-PORT-OF-LOADING       PIC X(5).
           05  ACCC-CARGO-CLASS           PIC X(4).
           05  ACCC-SETTLEMENT-DATE       PIC 9(8).
           05  ACCC-SETTLEMENT-DATE-R REDEFINES ACCC-SETTLEMENT-DATE.
               10  ACCC-YYYY  PIC 9(4).
               10  ACCC-MM    PIC 99.
               10  ACCC-DD    PIC 99.
           05  ACCC-UPDATED-TS            PIC X(26).
           05  ACCC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ACCC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ACCC-STATUS-CODE           PIC X(3).
           05  ACCC-VOYAGE-REF            PIC X(16).
           05  ACCC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ACCC-FILLER          PIC X(38).
