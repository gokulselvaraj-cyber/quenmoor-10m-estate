      * ==================================================================
      * COPYBOOK : DEDR01PV - AMER REINSURANCE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDR01PV.
           05  DEDR-REC-TYPE        PIC X(2).
           05  DEDR-DEDUCTIBLE-NO         PIC X(12).
           05  DEDR-REINSURANCE-REF       PIC X(12).
           05  DEDR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEDR-EFFECTIVE-DATE        PIC 9(8).
           05  DEDR-EFFECTIVE-DATE-R REDEFINES DEDR-EFFECTIVE-DATE.
               10  DEDR-YYYY  PIC 9(4).
               10  DEDR-MM    PIC 99.
               10  DEDR-DD    PIC 99.
           05  DEDR-CREATED-BY            PIC X(12).
           05  DEDR-COUNTRY-CODE          PIC X(2).
           05  DEDR-SETTLEMENT-DATE       PIC 9(8).
           05  DEDR-SETTLEMENT-DATE-R REDEFINES DEDR-SETTLEMENT-DATE.
               10  DEDR-YYYY  PIC 9(4).
               10  DEDR-MM    PIC 99.
               10  DEDR-DD    PIC 99.
           05  DEDR-EXPIRY-DATE           PIC 9(8).
           05  DEDR-EXPIRY-DATE-R REDEFINES DEDR-EXPIRY-DATE.
               10  DEDR-YYYY  PIC 9(4).
               10  DEDR-MM    PIC 99.
               10  DEDR-DD    PIC 99.
           05  DEDR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDR-CANCELLED-FLAG        PIC X.
           05  DEDR-CREATED-TS            PIC X(26).
           05  DEDR-INSURED-NAME          PIC X(60).
           05  DEDR-APPROVED-FLAG         PIC X.
           05  DEDR-FILLER          PIC X(35).
