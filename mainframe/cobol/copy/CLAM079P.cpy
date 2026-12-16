      * ==================================================================
      * COPYBOOK : CLAM079P - IBERIA1MARINE CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAM079P.
           05  CLAM-REC-TYPE        PIC X(2).
           05  CLAM-CLAIM-NO              PIC X(12).
           05  CLAM-MARINE-REF            PIC X(16).
           05  CLAM-APPROVED-FLAG         PIC X.
           05  CLAM-STATUS-CODE           PIC X(3).
           05  CLAM-VOYAGE-REF            PIC X(16).
           05  CLAM-CANCELLED-FLAG        PIC X.
           05  CLAM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAM-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAM-FILLER          PIC X(29).
