      * ==================================================================
      * COPYBOOK : POLR071C - NORDIC1REINSURANCE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLR071C.
           05  POLR-REC-TYPE        PIC X(2).
           05  POLR-POLICY-NO             PIC X(12).
           05  POLR-REINSURANCE-REF       PIC X(12).
           05  POLR-VOYAGE-REF            PIC X(16).
           05  POLR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  POLR-APPROVED-FLAG         PIC X.
           05  POLR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  POLR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  POLR-STATUS-CODE           PIC X(3).
           05  POLR-PERIL-CODE            PIC X(4).
           05  POLR-FILLER          PIC X(16).
