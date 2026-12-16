      * ==================================================================
      * COPYBOOK : INSR03KR - GULF REINSURANCE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSR03KR.
           05  INSR-REC-TYPE        PIC X(2).
           05  INSR-INSURED-NO            PIC X(12).
           05  INSR-REINSURANCE-REF       PIC X(16).
           05  INSR-VESSEL-NAME           PIC X(40).
           05  INSR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSR-QUANTITY              PIC S9(9) COMP.
           05  INSR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSR-SURVEYOR-REF          PIC X(12).
           05  INSR-COUNTRY-CODE          PIC X(2).
           05  INSR-PERIL-CODE            PIC X(4).
           05  INSR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSR-CREATED-BY            PIC X(12).
           05  INSR-LINE-COUNT            PIC S9(9) COMP.
           05  INSR-FILLER          PIC X(19).
