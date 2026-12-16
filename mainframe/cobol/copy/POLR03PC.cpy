      * ==================================================================
      * COPYBOOK : POLR03PC - GULF REINSURANCE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLR03PC.
           05  POLR-REC-TYPE        PIC X(2).
           05  POLR-POLICY-NO             PIC X(12).
           05  POLR-REINSURANCE-REF       PIC X(12).
           05  POLR-TREATY-REF            PIC X(12).
           05  POLR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  POLR-COUNTRY-CODE          PIC X(2).
           05  POLR-BROKER-REF            PIC X(14).
           05  POLR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLR-APPROVED-FLAG         PIC X.
           05  POLR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  POLR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  POLR-CANCELLED-FLAG        PIC X.
           05  POLR-FILLER          PIC X(16).
