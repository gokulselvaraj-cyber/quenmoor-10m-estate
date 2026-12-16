      * ==================================================================
      * COPYBOOK : LEDM01QD - AMER MARINE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDM01QD.
           05  LEDM-REC-TYPE        PIC X(2).
           05  LEDM-LEDGER-NO             PIC X(12).
           05  LEDM-MARINE-REF            PIC X(16).
           05  LEDM-VESSEL-NAME           PIC X(40).
           05  LEDM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDM-INSURED-NAME          PIC X(60).
           05  LEDM-CANCELLED-FLAG        PIC X.
           05  LEDM-PORT-OF-LOADING       PIC X(5).
           05  LEDM-REMARKS               PIC X(120).
           05  LEDM-FILLER          PIC X(29).
