      * ==================================================================
      * COPYBOOK : POLR01HC - APAC REINSURANCE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLR01HC.
           05  POLR-REC-TYPE        PIC X(2).
           05  POLR-POLICY-NO             PIC X(12).
           05  POLR-REINSURANCE-REF       PIC X(16).
           05  POLR-PRIORITY              PIC S9(9) COMP.
           05  POLR-STATUS-CODE           PIC X(3).
           05  POLR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  POLR-PERIL-CODE            PIC X(4).
           05  POLR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLR-INSURED-NAME          PIC X(60).
           05  POLR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLR-FILLER          PIC X(16).
