      * ==================================================================
      * COPYBOOK : DEDR001V - REINSURANCE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDR001V.
           05  DEDR-REC-TYPE        PIC X(2).
           05  DEDR-DEDUCTIBLE-NO         PIC X(12).
           05  DEDR-REINSURANCE-REF       PIC X(16).
           05  DEDR-PERIL-CODE            PIC X(4).
           05  DEDR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEDR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEDR-COUNTRY-CODE          PIC X(2).
           05  DEDR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDR-APPROVED-FLAG         PIC X.
           05  DEDR-VESSEL-NAME           PIC X(40).
           05  DEDR-QUANTITY              PIC S9(9) COMP.
           05  DEDR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEDR-FILLER          PIC X(35).
