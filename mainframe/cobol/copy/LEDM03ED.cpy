      * ==================================================================
      * COPYBOOK : LEDM03ED - GULF MARINE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDM03ED.
           05  LEDM-REC-TYPE        PIC X(2).
           05  LEDM-LEDGER-NO             PIC X(12).
           05  LEDM-MARINE-REF            PIC X(12).
           05  LEDM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LEDM-APPROVED-FLAG         PIC X.
           05  LEDM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LEDM-PRIORITY              PIC S9(9) COMP.
           05  LEDM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDM-STATUS-CODE           PIC X(3).
           05  LEDM-VESSEL-NAME           PIC X(40).
           05  LEDM-FILLER          PIC X(29).
