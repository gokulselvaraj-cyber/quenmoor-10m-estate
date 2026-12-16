      * ==================================================================
      * COPYBOOK : BORR00IL - REINSURANCE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORR00IL.
           05  BORR-REC-TYPE        PIC X(2).
           05  BORR-BORDEREAU-NO          PIC X(12).
           05  BORR-REINSURANCE-REF       PIC X(10).
           05  BORR-CREATED-BY            PIC X(12).
           05  BORR-CANCELLED-FLAG        PIC X.
           05  BORR-SURVEYOR-REF          PIC X(12).
           05  BORR-INSURED-NAME          PIC X(60).
           05  BORR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BORR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BORR-PORT-OF-LOADING       PIC X(5).
           05  BORR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BORR-STATUS-CODE           PIC X(3).
           05  BORR-FILLER          PIC X(37).
