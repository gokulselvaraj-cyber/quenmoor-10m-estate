      * ==================================================================
      * COPYBOOK : RENR01A5 - APAC REINSURANCE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENR01A5.
           05  RENR-REC-TYPE        PIC X(2).
           05  RENR-RENEWAL-NO            PIC X(12).
           05  RENR-REINSURANCE-REF       PIC X(10).
           05  RENR-INSURED-NAME          PIC X(60).
           05  RENR-QUANTITY              PIC S9(9) COMP.
           05  RENR-EFFECTIVE-DATE        PIC 9(8).
           05  RENR-EFFECTIVE-DATE-R REDEFINES RENR-EFFECTIVE-DATE.
               10  RENR-YYYY  PIC 9(4).
               10  RENR-MM    PIC 99.
               10  RENR-DD    PIC 99.
           05  RENR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RENR-PERIL-CODE            PIC X(4).
           05  RENR-BROKER-REF            PIC X(14).
           05  RENR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RENR-CURRENCY-CODE         PIC X(3).
           05  RENR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RENR-UPDATED-TS            PIC X(26).
           05  RENR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RENR-FILLER          PIC X(21).
