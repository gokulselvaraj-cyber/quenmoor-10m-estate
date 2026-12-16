      * ==================================================================
      * COPYBOOK : CERR087N - GULF1REINSURANCE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERR087N.
           05  CERR-REC-TYPE        PIC X(2).
           05  CERR-CERTIFICATE-NO        PIC X(12).
           05  CERR-REINSURANCE-REF       PIC X(12).
           05  CERR-EFFECTIVE-DATE        PIC 9(8).
           05  CERR-EFFECTIVE-DATE-R REDEFINES CERR-EFFECTIVE-DATE.
               10  CERR-YYYY  PIC 9(4).
               10  CERR-MM    PIC 99.
               10  CERR-DD    PIC 99.
           05  CERR-SURVEYOR-REF          PIC X(12).
           05  CERR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CERR-COUNTRY-CODE          PIC X(2).
           05  CERR-CARGO-CLASS           PIC X(4).
           05  CERR-APPROVED-FLAG         PIC X.
           05  CERR-SETTLEMENT-DATE       PIC 9(8).
           05  CERR-SETTLEMENT-DATE-R REDEFINES CERR-SETTLEMENT-DATE.
               10  CERR-YYYY  PIC 9(4).
               10  CERR-MM    PIC 99.
               10  CERR-DD    PIC 99.
           05  CERR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CERR-PORT-OF-LOADING       PIC X(5).
           05  CERR-PRIORITY              PIC S9(9) COMP.
           05  CERR-INSURED-NAME          PIC X(60).
           05  CERR-FILLER          PIC X(27).
