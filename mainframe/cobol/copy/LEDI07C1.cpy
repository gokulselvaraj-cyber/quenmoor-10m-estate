      * ==================================================================
      * COPYBOOK : LEDI07C1 - IBERIA1INLAND LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDI07C1.
           05  LEDI-REC-TYPE        PIC X(2).
           05  LEDI-LEDGER-NO             PIC X(12).
           05  LEDI-INLAND-REF            PIC X(16).
           05  LEDI-LIEN-FLAG             PIC X.
           05  LEDI-VESSEL-NAME           PIC X(40).
           05  LEDI-UPDATED-TS            PIC X(26).
           05  LEDI-PORT-OF-LOADING       PIC X(5).
           05  LEDI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDI-CURRENCY-CODE         PIC X(3).
           05  LEDI-CONTACT-EMAIL         PIC X(80).
           05  LEDI-TREATY-REF            PIC X(12).
           05  LEDI-PORT-OF-DISCHARGE     PIC X(5).
           05  LEDI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LEDI-SURVEYOR-REF          PIC X(12).
           05  LEDI-FILLER          PIC X(17).
