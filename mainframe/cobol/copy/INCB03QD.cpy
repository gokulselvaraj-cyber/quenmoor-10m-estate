      * ==================================================================
      * COPYBOOK : INCB03QD - GULF BROKER INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCB03QD.
           05  INCB-REC-TYPE        PIC X(2).
           05  INCB-INCIDENT-NO           PIC X(12).
           05  INCB-BROKER-REF            PIC X(16).
           05  INCB-REMARKS               PIC X(120).
           05  INCB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INCB-INSURED-NAME          PIC X(60).
           05  INCB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCB-APPROVED-FLAG         PIC X.
           05  INCB-PERIL-CODE            PIC X(4).
           05  INCB-PORT-OF-LOADING       PIC X(5).
           05  INCB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCB-FILLER          PIC X(29).
