      * ==================================================================
      * COPYBOOK : CERR04VN - LEVANT REINSURANCE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERR04VN.
           05  CERR-REC-TYPE        PIC X(2).
           05  CERR-CERTIFICATE-NO        PIC X(12).
           05  CERR-REINSURANCE-REF       PIC X(12).
           05  CERR-COUNTRY-CODE          PIC X(2).
           05  CERR-TREATY-REF            PIC X(12).
           05  CERR-QUANTITY              PIC S9(9) COMP.
           05  CERR-CARGO-CLASS           PIC X(4).
           05  CERR-CREATED-TS            PIC X(26).
           05  CERR-REMARKS               PIC X(120).
           05  CERR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CERR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CERR-FILLER          PIC X(27).
