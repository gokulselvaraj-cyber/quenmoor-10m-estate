      * ==================================================================
      * COPYBOOK : CERR00FN - REINSURANCE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERR00FN.
           05  CERR-REC-TYPE        PIC X(2).
           05  CERR-CERTIFICATE-NO        PIC X(12).
           05  CERR-REINSURANCE-REF       PIC X(10).
           05  CERR-LINE-COUNT            PIC S9(9) COMP.
           05  CERR-UPDATED-TS            PIC X(26).
           05  CERR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CERR-CREATED-TS            PIC X(26).
           05  CERR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CERR-PRIORITY              PIC S9(9) COMP.
           05  CERR-VOYAGE-REF            PIC X(16).
           05  CERR-CANCELLED-FLAG        PIC X.
           05  CERR-PORT-OF-DISCHARGE     PIC X(5).
           05  CERR-FILLER          PIC X(27).
