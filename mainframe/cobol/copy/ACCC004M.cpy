      * ==================================================================
      * COPYBOOK : ACCC004M - CARGO ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCC004M.
           05  ACCC-REC-TYPE        PIC X(2).
           05  ACCC-ACCUMULATION-NO       PIC X(12).
           05  ACCC-CARGO-REF             PIC X(10).
           05  ACCC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ACCC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ACCC-PORT-OF-LOADING       PIC X(5).
           05  ACCC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ACCC-CURRENCY-CODE         PIC X(3).
           05  ACCC-QUANTITY              PIC S9(9) COMP.
           05  ACCC-LINE-COUNT            PIC S9(9) COMP.
           05  ACCC-CONTACT-EMAIL         PIC X(80).
           05  ACCC-EFFECTIVE-DATE        PIC 9(8).
           05  ACCC-EFFECTIVE-DATE-R REDEFINES ACCC-EFFECTIVE-DATE.
               10  ACCC-YYYY  PIC 9(4).
               10  ACCC-MM    PIC 99.
               10  ACCC-DD    PIC 99.
           05  ACCC-SETTLEMENT-DATE       PIC 9(8).
           05  ACCC-SETTLEMENT-DATE-R REDEFINES ACCC-SETTLEMENT-DATE.
               10  ACCC-YYYY  PIC 9(4).
               10  ACCC-MM    PIC 99.
               10  ACCC-DD    PIC 99.
           05  ACCC-PERIL-CODE            PIC X(4).
           05  ACCC-SURVEYOR-REF          PIC X(12).
           05  ACCC-FILLER          PIC X(38).
