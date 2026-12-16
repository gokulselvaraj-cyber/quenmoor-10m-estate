      * ==================================================================
      * COPYBOOK : RENR00Q5 - EMEA REINSURANCE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENR00Q5.
           05  RENR-REC-TYPE        PIC X(2).
           05  RENR-RENEWAL-NO            PIC X(12).
           05  RENR-REINSURANCE-REF       PIC X(16).
           05  RENR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RENR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RENR-APPROVED-FLAG         PIC X.
           05  RENR-INSURED-NAME          PIC X(60).
           05  RENR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RENR-SURVEYOR-REF          PIC X(12).
           05  RENR-VOYAGE-REF            PIC X(16).
           05  RENR-SETTLEMENT-DATE       PIC 9(8).
           05  RENR-SETTLEMENT-DATE-R REDEFINES RENR-SETTLEMENT-DATE.
               10  RENR-YYYY  PIC 9(4).
               10  RENR-MM    PIC 99.
               10  RENR-DD    PIC 99.
           05  RENR-FILLER          PIC X(21).
