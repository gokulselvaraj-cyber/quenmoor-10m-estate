      * ==================================================================
      * COPYBOOK : CERR04BN - BALTIC REINSURANCE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERR04BN.
           05  CERR-REC-TYPE        PIC X(2).
           05  CERR-CERTIFICATE-NO        PIC X(12).
           05  CERR-REINSURANCE-REF       PIC X(12).
           05  CERR-CURRENCY-CODE         PIC X(3).
           05  CERR-REMARKS               PIC X(120).
           05  CERR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CERR-COUNTRY-CODE          PIC X(2).
           05  CERR-CREATED-TS            PIC X(26).
           05  CERR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CERR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERR-VOYAGE-REF            PIC X(16).
           05  CERR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CERR-SURVEYOR-REF          PIC X(12).
           05  CERR-UPDATED-TS            PIC X(26).
           05  CERR-FILLER          PIC X(27).
