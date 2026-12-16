      * ==================================================================
      * COPYBOOK : RECM05QN - APAC1MARINE RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECM05QN.
           05  RECM-REC-TYPE        PIC X(2).
           05  RECM-RECONCILIATION-NO     PIC X(12).
           05  RECM-MARINE-REF            PIC X(16).
           05  RECM-CARGO-CLASS           PIC X(4).
           05  RECM-PRIORITY              PIC S9(9) COMP.
           05  RECM-INSURED-NAME          PIC X(60).
           05  RECM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECM-CANCELLED-FLAG        PIC X.
           05  RECM-COUNTRY-CODE          PIC X(2).
           05  RECM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECM-VOYAGE-REF            PIC X(16).
           05  RECM-REMARKS               PIC X(120).
           05  RECM-FILLER          PIC X(39).
