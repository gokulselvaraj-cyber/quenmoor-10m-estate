      * ==================================================================
      * COPYBOOK : WARH02WN - IBERIA HULL WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARH02WN.
           05  WARH-REC-TYPE        PIC X(2).
           05  WARH-WARRANTY-NO           PIC X(12).
           05  WARH-HULL-REF              PIC X(12).
           05  WARH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  WARH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  WARH-CARGO-CLASS           PIC X(4).
           05  WARH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  WARH-PERIL-CODE            PIC X(4).
           05  WARH-CANCELLED-FLAG        PIC X.
           05  WARH-LIEN-FLAG             PIC X.
           05  WARH-FILLER          PIC X(39).
