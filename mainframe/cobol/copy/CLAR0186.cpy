      * ==================================================================
      * COPYBOOK : CLAR0186 - APAC REINSURANCE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAR0186.
           05  CLAR-REC-TYPE        PIC X(2).
           05  CLAR-CLAUSE-NO             PIC X(12).
           05  CLAR-REINSURANCE-REF       PIC X(16).
           05  CLAR-PERIL-CODE            PIC X(4).
           05  CLAR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAR-VESSEL-NAME           PIC X(40).
           05  CLAR-QUANTITY              PIC S9(9) COMP.
           05  CLAR-CREATED-BY            PIC X(12).
           05  CLAR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAR-CARGO-CLASS           PIC X(4).
           05  CLAR-FILLER          PIC X(22).
