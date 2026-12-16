      * ==================================================================
      * COPYBOOK : CONM07CO - IBERIA1MARINE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONM07CO.
           05  CONM-REC-TYPE        PIC X(2).
           05  CONM-CONDITION-NO          PIC X(12).
           05  CONM-MARINE-REF            PIC X(16).
           05  CONM-CREATED-BY            PIC X(12).
           05  CONM-SETTLEMENT-DATE       PIC 9(8).
           05  CONM-SETTLEMENT-DATE-R REDEFINES CONM-SETTLEMENT-DATE.
               10  CONM-YYYY  PIC 9(4).
               10  CONM-MM    PIC 99.
               10  CONM-DD    PIC 99.
           05  CONM-REMARKS               PIC X(120).
           05  CONM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONM-BROKER-REF            PIC X(14).
           05  CONM-CARGO-CLASS           PIC X(4).
           05  CONM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONM-INSURED-NAME          PIC X(60).
           05  CONM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONM-FILLER          PIC X(16).
