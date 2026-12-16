      * ==================================================================
      * COPYBOOK : CERR05FN - EMEA1REINSURANCE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERR05FN.
           05  CERR-REC-TYPE        PIC X(2).
           05  CERR-CERTIFICATE-NO        PIC X(12).
           05  CERR-REINSURANCE-REF       PIC X(16).
           05  CERR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERR-UPDATED-TS            PIC X(26).
           05  CERR-SETTLEMENT-DATE       PIC 9(8).
           05  CERR-SETTLEMENT-DATE-R REDEFINES CERR-SETTLEMENT-DATE.
               10  CERR-YYYY  PIC 9(4).
               10  CERR-MM    PIC 99.
               10  CERR-DD    PIC 99.
           05  CERR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CERR-CURRENCY-CODE         PIC X(3).
           05  CERR-VESSEL-NAME           PIC X(40).
           05  CERR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CERR-FILLER          PIC X(27).
