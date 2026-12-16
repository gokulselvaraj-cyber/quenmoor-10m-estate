      * ==================================================================
      * COPYBOOK : RENR03I5 - GULF REINSURANCE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENR03I5.
           05  RENR-REC-TYPE        PIC X(2).
           05  RENR-RENEWAL-NO            PIC X(12).
           05  RENR-REINSURANCE-REF       PIC X(16).
           05  RENR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RENR-VESSEL-NAME           PIC X(40).
           05  RENR-CREATED-BY            PIC X(12).
           05  RENR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RENR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RENR-EXPIRY-DATE           PIC 9(8).
           05  RENR-EXPIRY-DATE-R REDEFINES RENR-EXPIRY-DATE.
               10  RENR-YYYY  PIC 9(4).
               10  RENR-MM    PIC 99.
               10  RENR-DD    PIC 99.
           05  RENR-PORT-OF-DISCHARGE     PIC X(5).
           05  RENR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RENR-UPDATED-TS            PIC X(26).
           05  RENR-CARGO-CLASS           PIC X(4).
           05  RENR-FILLER          PIC X(21).
