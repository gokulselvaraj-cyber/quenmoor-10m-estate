      * ==================================================================
      * COPYBOOK : CLAR033P - IBERIA REINSURANCE CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAR033P.
           05  CLAR-REC-TYPE        PIC X(2).
           05  CLAR-CLAIM-NO              PIC X(12).
           05  CLAR-REINSURANCE-REF       PIC X(12).
           05  CLAR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAR-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAR-CURRENCY-CODE         PIC X(3).
           05  CLAR-SURVEYOR-REF          PIC X(12).
           05  CLAR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAR-VOYAGE-REF            PIC X(16).
           05  CLAR-STATUS-CODE           PIC X(3).
           05  CLAR-FILLER          PIC X(29).
