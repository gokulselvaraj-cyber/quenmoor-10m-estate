      * ==================================================================
      * COPYBOOK : RENR0425 - BALTIC REINSURANCE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENR0425.
           05  RENR-REC-TYPE        PIC X(2).
           05  RENR-RENEWAL-NO            PIC X(12).
           05  RENR-REINSURANCE-REF       PIC X(10).
           05  RENR-QUANTITY              PIC S9(9) COMP.
           05  RENR-CREATED-TS            PIC X(26).
           05  RENR-SURVEYOR-REF          PIC X(12).
           05  RENR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RENR-COUNTRY-CODE          PIC X(2).
           05  RENR-PORT-OF-DISCHARGE     PIC X(5).
           05  RENR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RENR-APPROVED-FLAG         PIC X.
           05  RENR-LIEN-FLAG             PIC X.
           05  RENR-INSURED-NAME          PIC X(60).
           05  RENR-FILLER          PIC X(21).
