      * ==================================================================
      * COPYBOOK : RENR06U5 - NORDIC1REINSURANCE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENR06U5.
           05  RENR-REC-TYPE        PIC X(2).
           05  RENR-RENEWAL-NO            PIC X(12).
           05  RENR-REINSURANCE-REF       PIC X(12).
           05  RENR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RENR-CANCELLED-FLAG        PIC X.
           05  RENR-INSURED-NAME          PIC X(60).
           05  RENR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENR-PORT-OF-DISCHARGE     PIC X(5).
           05  RENR-VESSEL-NAME           PIC X(40).
           05  RENR-CURRENCY-CODE         PIC X(3).
           05  RENR-FILLER          PIC X(21).
