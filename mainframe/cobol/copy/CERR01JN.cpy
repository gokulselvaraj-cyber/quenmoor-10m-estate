      * ==================================================================
      * COPYBOOK : CERR01JN - APAC REINSURANCE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERR01JN.
           05  CERR-REC-TYPE        PIC X(2).
           05  CERR-CERTIFICATE-NO        PIC X(12).
           05  CERR-REINSURANCE-REF       PIC X(12).
           05  CERR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CERR-SURVEYOR-REF          PIC X(12).
           05  CERR-CONTACT-EMAIL         PIC X(80).
           05  CERR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CERR-COUNTRY-CODE          PIC X(2).
           05  CERR-TREATY-REF            PIC X(12).
           05  CERR-VOYAGE-REF            PIC X(16).
           05  CERR-CARGO-CLASS           PIC X(4).
           05  CERR-CURRENCY-CODE         PIC X(3).
           05  CERR-LIEN-FLAG             PIC X.
           05  CERR-PORT-OF-DISCHARGE     PIC X(5).
           05  CERR-FILLER          PIC X(27).
