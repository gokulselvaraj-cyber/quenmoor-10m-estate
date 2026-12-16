      * ==================================================================
      * COPYBOOK : RENR0565 - EMEA1REINSURANCE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENR0565.
           05  RENR-REC-TYPE        PIC X(2).
           05  RENR-RENEWAL-NO            PIC X(12).
           05  RENR-REINSURANCE-REF       PIC X(10).
           05  RENR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENR-CREATED-TS            PIC X(26).
           05  RENR-COUNTRY-CODE          PIC X(2).
           05  RENR-PRIORITY              PIC S9(9) COMP.
           05  RENR-SETTLEMENT-DATE       PIC 9(8).
           05  RENR-SETTLEMENT-DATE-R REDEFINES RENR-SETTLEMENT-DATE.
               10  RENR-YYYY  PIC 9(4).
               10  RENR-MM    PIC 99.
               10  RENR-DD    PIC 99.
           05  RENR-VESSEL-NAME           PIC X(40).
           05  RENR-SURVEYOR-REF          PIC X(12).
           05  RENR-TREATY-REF            PIC X(12).
           05  RENR-REMARKS               PIC X(120).
           05  RENR-STATUS-CODE           PIC X(3).
           05  RENR-INSURED-NAME          PIC X(60).
           05  RENR-UPDATED-TS            PIC X(26).
           05  RENR-FILLER          PIC X(21).
