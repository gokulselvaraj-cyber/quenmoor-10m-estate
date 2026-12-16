      * ==================================================================
      * COPYBOOK : DEPR07R9 - IBERIA1REINSURANCE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPR07R9.
           05  DEPR-REC-TYPE        PIC X(2).
           05  DEPR-DEPOT-NO              PIC X(12).
           05  DEPR-REINSURANCE-REF       PIC X(10).
           05  DEPR-INSURED-NAME          PIC X(60).
           05  DEPR-EFFECTIVE-DATE        PIC 9(8).
           05  DEPR-EFFECTIVE-DATE-R REDEFINES DEPR-EFFECTIVE-DATE.
               10  DEPR-YYYY  PIC 9(4).
               10  DEPR-MM    PIC 99.
               10  DEPR-DD    PIC 99.
           05  DEPR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEPR-LIEN-FLAG             PIC X.
           05  DEPR-REMARKS               PIC X(120).
           05  DEPR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPR-CARGO-CLASS           PIC X(4).
           05  DEPR-FILLER          PIC X(37).
