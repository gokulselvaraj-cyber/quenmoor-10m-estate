      * ==================================================================
      * COPYBOOK : ACCC040M - BALTIC CARGO ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCC040M.
           05  ACCC-REC-TYPE        PIC X(2).
           05  ACCC-ACCUMULATION-NO       PIC X(12).
           05  ACCC-CARGO-REF             PIC X(10).
           05  ACCC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ACCC-PORT-OF-LOADING       PIC X(5).
           05  ACCC-APPROVED-FLAG         PIC X.
           05  ACCC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ACCC-VOYAGE-REF            PIC X(16).
           05  ACCC-PRIORITY              PIC S9(9) COMP.
           05  ACCC-SETTLEMENT-DATE       PIC 9(8).
           05  ACCC-SETTLEMENT-DATE-R REDEFINES ACCC-SETTLEMENT-DATE.
               10  ACCC-YYYY  PIC 9(4).
               10  ACCC-MM    PIC 99.
               10  ACCC-DD    PIC 99.
           05  ACCC-TREATY-REF            PIC X(12).
           05  ACCC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCC-SURVEYOR-REF          PIC X(12).
           05  ACCC-FILLER          PIC X(38).
