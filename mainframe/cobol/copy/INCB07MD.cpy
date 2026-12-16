      * ==================================================================
      * COPYBOOK : INCB07MD - IBERIA1BROKER INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCB07MD.
           05  INCB-REC-TYPE        PIC X(2).
           05  INCB-INCIDENT-NO           PIC X(12).
           05  INCB-BROKER-REF            PIC X(16).
           05  INCB-LIEN-FLAG             PIC X.
           05  INCB-LINE-COUNT            PIC S9(9) COMP.
           05  INCB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCB-PORT-OF-DISCHARGE     PIC X(5).
           05  INCB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INCB-SURVEYOR-REF          PIC X(12).
           05  INCB-STATUS-CODE           PIC X(3).
           05  INCB-PRIORITY              PIC S9(9) COMP.
           05  INCB-APPROVED-FLAG         PIC X.
           05  INCB-FILLER          PIC X(29).
