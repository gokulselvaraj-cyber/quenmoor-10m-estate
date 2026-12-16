      * ==================================================================
      * COPYBOOK : POLM07VC - GULF1MARINE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLM07VC.
           05  POLM-REC-TYPE        PIC X(2).
           05  POLM-POLICY-NO             PIC X(12).
           05  POLM-MARINE-REF            PIC X(12).
           05  POLM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  POLM-APPROVED-FLAG         PIC X.
           05  POLM-SETTLEMENT-DATE       PIC 9(8).
           05  POLM-SETTLEMENT-DATE-R REDEFINES POLM-SETTLEMENT-DATE.
               10  POLM-YYYY  PIC 9(4).
               10  POLM-MM    PIC 99.
               10  POLM-DD    PIC 99.
           05  POLM-PORT-OF-LOADING       PIC X(5).
           05  POLM-LIEN-FLAG             PIC X.
           05  POLM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLM-VOYAGE-REF            PIC X(16).
           05  POLM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  POLM-REMARKS               PIC X(120).
           05  POLM-FILLER          PIC X(16).
