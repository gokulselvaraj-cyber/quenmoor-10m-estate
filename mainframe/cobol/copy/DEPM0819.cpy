      * ==================================================================
      * COPYBOOK : DEPM0819 - GULF1MARINE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPM0819.
           05  DEPM-REC-TYPE        PIC X(2).
           05  DEPM-DEPOT-NO              PIC X(12).
           05  DEPM-MARINE-REF            PIC X(12).
           05  DEPM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPM-VESSEL-NAME           PIC X(40).
           05  DEPM-INSURED-NAME          PIC X(60).
           05  DEPM-CARGO-CLASS           PIC X(4).
           05  DEPM-APPROVED-FLAG         PIC X.
           05  DEPM-LINE-COUNT            PIC S9(9) COMP.
           05  DEPM-TREATY-REF            PIC X(12).
           05  DEPM-CANCELLED-FLAG        PIC X.
           05  DEPM-PORT-OF-LOADING       PIC X(5).
           05  DEPM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEPM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEPM-FILLER          PIC X(37).
