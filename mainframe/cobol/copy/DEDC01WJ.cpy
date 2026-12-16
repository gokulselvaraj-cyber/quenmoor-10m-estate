      * ==================================================================
      * COPYBOOK : DEDC01WJ - AMER CARGO DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDC01WJ.
           05  DEDC-REC-TYPE        PIC X(2).
           05  DEDC-DEDUCTIBLE-NO         PIC X(12).
           05  DEDC-CARGO-REF             PIC X(12).
           05  DEDC-SETTLEMENT-DATE       PIC 9(8).
           05  DEDC-SETTLEMENT-DATE-R REDEFINES DEDC-SETTLEMENT-DATE.
               10  DEDC-YYYY  PIC 9(4).
               10  DEDC-MM    PIC 99.
               10  DEDC-DD    PIC 99.
           05  DEDC-SURVEYOR-REF          PIC X(12).
           05  DEDC-TREATY-REF            PIC X(12).
           05  DEDC-CURRENCY-CODE         PIC X(3).
           05  DEDC-LIEN-FLAG             PIC X.
           05  DEDC-APPROVED-FLAG         PIC X.
           05  DEDC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEDC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEDC-EXPIRY-DATE           PIC 9(8).
           05  DEDC-EXPIRY-DATE-R REDEFINES DEDC-EXPIRY-DATE.
               10  DEDC-YYYY  PIC 9(4).
               10  DEDC-MM    PIC 99.
               10  DEDC-DD    PIC 99.
           05  DEDC-UPDATED-TS            PIC X(26).
           05  DEDC-VOYAGE-REF            PIC X(16).
           05  DEDC-FILLER          PIC X(35).
