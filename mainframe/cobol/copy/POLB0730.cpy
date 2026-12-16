      * ==================================================================
      * COPYBOOK : POLB0730 - NORDIC1BROKER POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLB0730.
           05  POLB-REC-TYPE        PIC X(2).
           05  POLB-POLICY-NO             PIC X(12).
           05  POLB-BROKER-REF            PIC X(12).
           05  POLB-INSURED-NAME          PIC X(60).
           05  POLB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  POLB-SURVEYOR-REF          PIC X(12).
           05  POLB-VOYAGE-REF            PIC X(16).
           05  POLB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLB-PORT-OF-LOADING       PIC X(5).
           05  POLB-QUANTITY              PIC S9(9) COMP.
           05  POLB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  POLB-APPROVED-FLAG         PIC X.
           05  POLB-FILLER          PIC X(28).
