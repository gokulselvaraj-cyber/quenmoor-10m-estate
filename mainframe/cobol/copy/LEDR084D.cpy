      * ==================================================================
      * COPYBOOK : LEDR084D - GULF1REINSURANCE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDR084D.
           05  LEDR-REC-TYPE        PIC X(2).
           05  LEDR-LEDGER-NO             PIC X(12).
           05  LEDR-REINSURANCE-REF       PIC X(10).
           05  LEDR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDR-STATUS-CODE           PIC X(3).
           05  LEDR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDR-APPROVED-FLAG         PIC X.
           05  LEDR-INSURED-NAME          PIC X(60).
           05  LEDR-SURVEYOR-REF          PIC X(12).
           05  LEDR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LEDR-VOYAGE-REF            PIC X(16).
           05  LEDR-FILLER          PIC X(29).
