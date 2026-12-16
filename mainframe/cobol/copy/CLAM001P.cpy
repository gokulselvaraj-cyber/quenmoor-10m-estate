      * ==================================================================
      * COPYBOOK : CLAM001P - MARINE CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAM001P.
           05  CLAM-REC-TYPE        PIC X(2).
           05  CLAM-CLAIM-NO              PIC X(12).
           05  CLAM-MARINE-REF            PIC X(10).
           05  CLAM-REMARKS               PIC X(120).
           05  CLAM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAM-CURRENCY-CODE         PIC X(3).
           05  CLAM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAM-PRIORITY              PIC S9(9) COMP.
           05  CLAM-SURVEYOR-REF          PIC X(12).
           05  CLAM-LIEN-FLAG             PIC X.
           05  CLAM-APPROVED-FLAG         PIC X.
           05  CLAM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAM-INSURED-NAME          PIC X(60).
           05  CLAM-FILLER          PIC X(29).
