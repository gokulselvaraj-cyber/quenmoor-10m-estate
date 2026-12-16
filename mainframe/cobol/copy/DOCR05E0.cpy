      * ==================================================================
      * COPYBOOK : DOCR05E0 - EMEA1REINSURANCE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCR05E0.
           05  DOCR-REC-TYPE        PIC X(2).
           05  DOCR-DOCUMENT-NO           PIC X(12).
           05  DOCR-REINSURANCE-REF       PIC X(10).
           05  DOCR-VOYAGE-REF            PIC X(16).
           05  DOCR-SURVEYOR-REF          PIC X(12).
           05  DOCR-PERIL-CODE            PIC X(4).
           05  DOCR-VESSEL-NAME           PIC X(40).
           05  DOCR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DOCR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCR-CARGO-CLASS           PIC X(4).
           05  DOCR-REMARKS               PIC X(120).
           05  DOCR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DOCR-LINE-COUNT            PIC S9(9) COMP.
           05  DOCR-FILLER          PIC X(16).
