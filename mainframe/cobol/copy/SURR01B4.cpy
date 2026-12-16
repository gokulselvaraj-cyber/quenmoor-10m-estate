      * ==================================================================
      * COPYBOOK : SURR01B4 - APAC REINSURANCE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURR01B4.
           05  SURR-REC-TYPE        PIC X(2).
           05  SURR-SURVEYOR-NO           PIC X(12).
           05  SURR-REINSURANCE-REF       PIC X(10).
           05  SURR-PORT-OF-DISCHARGE     PIC X(5).
           05  SURR-COUNTRY-CODE          PIC X(2).
           05  SURR-VESSEL-NAME           PIC X(40).
           05  SURR-PRIORITY              PIC S9(9) COMP.
           05  SURR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SURR-INSURED-NAME          PIC X(60).
           05  SURR-CREATED-TS            PIC X(26).
           05  SURR-FILLER          PIC X(32).
