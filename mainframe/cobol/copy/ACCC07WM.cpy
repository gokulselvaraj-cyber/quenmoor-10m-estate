      * ==================================================================
      * COPYBOOK : ACCC07WM - GULF1CARGO ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCC07WM.
           05  ACCC-REC-TYPE        PIC X(2).
           05  ACCC-ACCUMULATION-NO       PIC X(12).
           05  ACCC-CARGO-REF             PIC X(12).
           05  ACCC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ACCC-QUANTITY              PIC S9(9) COMP.
           05  ACCC-VOYAGE-REF            PIC X(16).
           05  ACCC-CURRENCY-CODE         PIC X(3).
           05  ACCC-TREATY-REF            PIC X(12).
           05  ACCC-CANCELLED-FLAG        PIC X.
           05  ACCC-UPDATED-TS            PIC X(26).
           05  ACCC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ACCC-SETTLEMENT-DATE       PIC 9(8).
           05  ACCC-SETTLEMENT-DATE-R REDEFINES ACCC-SETTLEMENT-DATE.
               10  ACCC-YYYY  PIC 9(4).
               10  ACCC-MM    PIC 99.
               10  ACCC-DD    PIC 99.
           05  ACCC-VESSEL-NAME           PIC X(40).
           05  ACCC-FILLER          PIC X(38).
