      * ==================================================================
      * COPYBOOK : LEDR070D - NORDIC1REINSURANCE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDR070D.
           05  LEDR-REC-TYPE        PIC X(2).
           05  LEDR-LEDGER-NO             PIC X(12).
           05  LEDR-REINSURANCE-REF       PIC X(16).
           05  LEDR-PORT-OF-DISCHARGE     PIC X(5).
           05  LEDR-LIEN-FLAG             PIC X.
           05  LEDR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LEDR-PRIORITY              PIC S9(9) COMP.
           05  LEDR-APPROVED-FLAG         PIC X.
           05  LEDR-PORT-OF-LOADING       PIC X(5).
           05  LEDR-VESSEL-NAME           PIC X(40).
           05  LEDR-REMARKS               PIC X(120).
           05  LEDR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDR-FILLER          PIC X(29).
