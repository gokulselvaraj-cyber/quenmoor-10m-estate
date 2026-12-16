      * ==================================================================
      * COPYBOOK : CONM07WO - GULF1MARINE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONM07WO.
           05  CONM-REC-TYPE        PIC X(2).
           05  CONM-CONDITION-NO          PIC X(12).
           05  CONM-MARINE-REF            PIC X(12).
           05  CONM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONM-CARGO-CLASS           PIC X(4).
           05  CONM-PORT-OF-LOADING       PIC X(5).
           05  CONM-CANCELLED-FLAG        PIC X.
           05  CONM-VOYAGE-REF            PIC X(16).
           05  CONM-PERIL-CODE            PIC X(4).
           05  CONM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONM-FILLER          PIC X(16).
