      * ==================================================================
      * COPYBOOK : DEPI00UX - EMEA INLAND DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPI00UX.
           05  DEPI-REC-TYPE        PIC X(2).
           05  DEPI-DEPOT-NO              PIC X(12).
           05  DEPI-INLAND-REF            PIC X(16).
           05  DEPI-VESSEL-NAME           PIC X(40).
           05  DEPI-APPROVED-FLAG         PIC X.
           05  DEPI-CREATED-BY            PIC X(12).
           05  DEPI-PERIL-CODE            PIC X(4).
           05  DEPI-INSURED-NAME          PIC X(60).
           05  DEPI-COUNTRY-CODE          PIC X(2).
           05  DEPI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEPI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEPI-CURRENCY-CODE         PIC X(3).
           05  DEPI-SURVEYOR-REF          PIC X(12).
           05  DEPI-SETTLEMENT-DATE       PIC 9(8).
           05  DEPI-SETTLEMENT-DATE-R REDEFINES DEPI-SETTLEMENT-DATE.
               10  DEPI-YYYY  PIC 9(4).
               10  DEPI-MM    PIC 99.
               10  DEPI-DD    PIC 99.
           05  DEPI-CARGO-CLASS           PIC X(4).
           05  DEPI-FILLER          PIC X(25).
