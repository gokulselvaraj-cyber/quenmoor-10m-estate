      * ==================================================================
      * COPYBOOK : INSO03PR - GULF OFFSHORE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSO03PR.
           05  INSO-REC-TYPE        PIC X(2).
           05  INSO-INSURED-NO            PIC X(12).
           05  INSO-OFFSHORE-REF          PIC X(12).
           05  INSO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSO-CREATED-BY            PIC X(12).
           05  INSO-PERIL-CODE            PIC X(4).
           05  INSO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSO-APPROVED-FLAG         PIC X.
           05  INSO-STATUS-CODE           PIC X(3).
           05  INSO-FILLER          PIC X(31).
