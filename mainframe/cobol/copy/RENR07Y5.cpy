      * ==================================================================
      * COPYBOOK : RENR07Y5 - GULF1REINSURANCE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENR07Y5.
           05  RENR-REC-TYPE        PIC X(2).
           05  RENR-RENEWAL-NO            PIC X(12).
           05  RENR-REINSURANCE-REF       PIC X(10).
           05  RENR-BROKER-REF            PIC X(14).
           05  RENR-TREATY-REF            PIC X(12).
           05  RENR-CARGO-CLASS           PIC X(4).
           05  RENR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RENR-PORT-OF-DISCHARGE     PIC X(5).
           05  RENR-UPDATED-TS            PIC X(26).
           05  RENR-PORT-OF-LOADING       PIC X(5).
           05  RENR-STATUS-CODE           PIC X(3).
           05  RENR-CREATED-BY            PIC X(12).
           05  RENR-FILLER          PIC X(21).
