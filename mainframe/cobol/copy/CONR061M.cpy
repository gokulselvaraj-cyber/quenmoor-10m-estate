      * ==================================================================
      * COPYBOOK : CONR061M - APAC1REINSURANCE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONR061M.
           05  CONR-REC-TYPE        PIC X(2).
           05  CONR-CONTAINER-NO          PIC X(12).
           05  CONR-REINSURANCE-REF       PIC X(12).
           05  CONR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONR-PORT-OF-LOADING       PIC X(5).
           05  CONR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONR-PRIORITY              PIC S9(9) COMP.
           05  CONR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONR-LIEN-FLAG             PIC X.
           05  CONR-SURVEYOR-REF          PIC X(12).
           05  CONR-COUNTRY-CODE          PIC X(2).
           05  CONR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONR-FILLER          PIC X(26).
