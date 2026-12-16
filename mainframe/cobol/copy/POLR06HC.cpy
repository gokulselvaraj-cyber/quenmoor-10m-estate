      * ==================================================================
      * COPYBOOK : POLR06HC - AMER1REINSURANCE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLR06HC.
           05  POLR-REC-TYPE        PIC X(2).
           05  POLR-POLICY-NO             PIC X(12).
           05  POLR-REINSURANCE-REF       PIC X(16).
           05  POLR-REMARKS               PIC X(120).
           05  POLR-CONTACT-EMAIL         PIC X(80).
           05  POLR-CREATED-BY            PIC X(12).
           05  POLR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  POLR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  POLR-SURVEYOR-REF          PIC X(12).
           05  POLR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  POLR-FILLER          PIC X(16).
