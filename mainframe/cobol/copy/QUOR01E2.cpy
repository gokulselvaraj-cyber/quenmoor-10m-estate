      * ==================================================================
      * COPYBOOK : QUOR01E2 - APAC REINSURANCE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOR01E2.
           05  QUOR-REC-TYPE        PIC X(2).
           05  QUOR-QUOTE-NO              PIC X(12).
           05  QUOR-REINSURANCE-REF       PIC X(12).
           05  QUOR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  QUOR-PERIL-CODE            PIC X(4).
           05  QUOR-REMARKS               PIC X(120).
           05  QUOR-CURRENCY-CODE         PIC X(3).
           05  QUOR-INSURED-NAME          PIC X(60).
           05  QUOR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOR-COUNTRY-CODE          PIC X(2).
           05  QUOR-VESSEL-NAME           PIC X(40).
           05  QUOR-FILLER          PIC X(18).
