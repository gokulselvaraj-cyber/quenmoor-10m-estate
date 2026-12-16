      * ==================================================================
      * COPYBOOK : CLAM051P - EMEA1MARINE CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAM051P.
           05  CLAM-REC-TYPE        PIC X(2).
           05  CLAM-CLAIM-NO              PIC X(12).
           05  CLAM-MARINE-REF            PIC X(12).
           05  CLAM-CREATED-TS            PIC X(26).
           05  CLAM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAM-CREATED-BY            PIC X(12).
           05  CLAM-PORT-OF-LOADING       PIC X(5).
           05  CLAM-REMARKS               PIC X(120).
           05  CLAM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAM-APPROVED-FLAG         PIC X.
           05  CLAM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAM-FILLER          PIC X(29).
