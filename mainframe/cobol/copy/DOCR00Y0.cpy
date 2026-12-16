      * ==================================================================
      * COPYBOOK : DOCR00Y0 - EMEA REINSURANCE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCR00Y0.
           05  DOCR-REC-TYPE        PIC X(2).
           05  DOCR-DOCUMENT-NO           PIC X(12).
           05  DOCR-REINSURANCE-REF       PIC X(10).
           05  DOCR-VOYAGE-REF            PIC X(16).
           05  DOCR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DOCR-CREATED-TS            PIC X(26).
           05  DOCR-CREATED-BY            PIC X(12).
           05  DOCR-PORT-OF-LOADING       PIC X(5).
           05  DOCR-PERIL-CODE            PIC X(4).
           05  DOCR-PRIORITY              PIC S9(9) COMP.
           05  DOCR-FILLER          PIC X(16).
