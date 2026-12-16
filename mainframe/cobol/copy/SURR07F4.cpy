      * ==================================================================
      * COPYBOOK : SURR07F4 - IBERIA1REINSURANCE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURR07F4.
           05  SURR-REC-TYPE        PIC X(2).
           05  SURR-SURVEYOR-NO           PIC X(12).
           05  SURR-REINSURANCE-REF       PIC X(10).
           05  SURR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURR-VESSEL-NAME           PIC X(40).
           05  SURR-COUNTRY-CODE          PIC X(2).
           05  SURR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SURR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SURR-PORT-OF-LOADING       PIC X(5).
           05  SURR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SURR-FILLER          PIC X(32).
