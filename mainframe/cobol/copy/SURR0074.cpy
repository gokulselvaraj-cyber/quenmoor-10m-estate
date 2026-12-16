      * ==================================================================
      * COPYBOOK : SURR0074 - REINSURANCE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURR0074.
           05  SURR-REC-TYPE        PIC X(2).
           05  SURR-SURVEYOR-NO           PIC X(12).
           05  SURR-REINSURANCE-REF       PIC X(16).
           05  SURR-PORT-OF-LOADING       PIC X(5).
           05  SURR-PRIORITY              PIC S9(9) COMP.
           05  SURR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SURR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURR-STATUS-CODE           PIC X(3).
           05  SURR-INSURED-NAME          PIC X(60).
           05  SURR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SURR-FILLER          PIC X(32).
