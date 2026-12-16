      * ==================================================================
      * COPYBOOK : RENP0295 - NORDIC PROJECT RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENP0295.
           05  RENP-REC-TYPE        PIC X(2).
           05  RENP-RENEWAL-NO            PIC X(12).
           05  RENP-PROJECT-REF           PIC X(10).
           05  RENP-SETTLEMENT-DATE       PIC 9(8).
           05  RENP-SETTLEMENT-DATE-R REDEFINES RENP-SETTLEMENT-DATE.
               10  RENP-YYYY  PIC 9(4).
               10  RENP-MM    PIC 99.
               10  RENP-DD    PIC 99.
           05  RENP-PRIORITY              PIC S9(9) COMP.
           05  RENP-CARGO-CLASS           PIC X(4).
           05  RENP-PORT-OF-DISCHARGE     PIC X(5).
           05  RENP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RENP-CREATED-TS            PIC X(26).
           05  RENP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENP-CANCELLED-FLAG        PIC X.
           05  RENP-COUNTRY-CODE          PIC X(2).
           05  RENP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RENP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RENP-BROKER-REF            PIC X(14).
           05  RENP-FILLER          PIC X(33).
