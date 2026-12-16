      * ==================================================================
      * COPYBOOK : CERR037N - IBERIA REINSURANCE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERR037N.
           05  CERR-REC-TYPE        PIC X(2).
           05  CERR-CERTIFICATE-NO        PIC X(12).
           05  CERR-REINSURANCE-REF       PIC X(10).
           05  CERR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CERR-PRIORITY              PIC S9(9) COMP.
           05  CERR-CARGO-CLASS           PIC X(4).
           05  CERR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CERR-CREATED-TS            PIC X(26).
           05  CERR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERR-EFFECTIVE-DATE        PIC 9(8).
           05  CERR-EFFECTIVE-DATE-R REDEFINES CERR-EFFECTIVE-DATE.
               10  CERR-YYYY  PIC 9(4).
               10  CERR-MM    PIC 99.
               10  CERR-DD    PIC 99.
           05  CERR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CERR-FILLER          PIC X(27).
