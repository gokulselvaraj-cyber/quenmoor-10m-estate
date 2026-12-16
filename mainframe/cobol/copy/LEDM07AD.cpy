      * ==================================================================
      * COPYBOOK : LEDM07AD - IBERIA1MARINE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDM07AD.
           05  LEDM-REC-TYPE        PIC X(2).
           05  LEDM-LEDGER-NO             PIC X(12).
           05  LEDM-MARINE-REF            PIC X(10).
           05  LEDM-PERIL-CODE            PIC X(4).
           05  LEDM-VESSEL-NAME           PIC X(40).
           05  LEDM-CREATED-BY            PIC X(12).
           05  LEDM-PORT-OF-LOADING       PIC X(5).
           05  LEDM-CURRENCY-CODE         PIC X(3).
           05  LEDM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LEDM-CONTACT-EMAIL         PIC X(80).
           05  LEDM-VOYAGE-REF            PIC X(16).
           05  LEDM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDM-FILLER          PIC X(29).
