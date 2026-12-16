      * ==================================================================
      * COPYBOOK : ALLR07QA - IBERIA1REINSURANCE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLR07QA.
           05  ALLR-REC-TYPE        PIC X(2).
           05  ALLR-ALLOCATION-NO         PIC X(12).
           05  ALLR-REINSURANCE-REF       PIC X(10).
           05  ALLR-PORT-OF-LOADING       PIC X(5).
           05  ALLR-UPDATED-TS            PIC X(26).
           05  ALLR-CONTACT-EMAIL         PIC X(80).
           05  ALLR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ALLR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ALLR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLR-PORT-OF-DISCHARGE     PIC X(5).
           05  ALLR-VOYAGE-REF            PIC X(16).
           05  ALLR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ALLR-TREATY-REF            PIC X(12).
           05  ALLR-SURVEYOR-REF          PIC X(12).
           05  ALLR-FILLER          PIC X(26).
