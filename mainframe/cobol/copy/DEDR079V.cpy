      * ==================================================================
      * COPYBOOK : DEDR079V - IBERIA1REINSURANCE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDR079V.
           05  DEDR-REC-TYPE        PIC X(2).
           05  DEDR-DEDUCTIBLE-NO         PIC X(12).
           05  DEDR-REINSURANCE-REF       PIC X(10).
           05  DEDR-APPROVED-FLAG         PIC X.
           05  DEDR-SURVEYOR-REF          PIC X(12).
           05  DEDR-PERIL-CODE            PIC X(4).
           05  DEDR-REMARKS               PIC X(120).
           05  DEDR-CREATED-BY            PIC X(12).
           05  DEDR-COUNTRY-CODE          PIC X(2).
           05  DEDR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEDR-CARGO-CLASS           PIC X(4).
           05  DEDR-LIEN-FLAG             PIC X.
           05  DEDR-BROKER-REF            PIC X(14).
           05  DEDR-FILLER          PIC X(35).
