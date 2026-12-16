      * ==================================================================
      * COPYBOOK : ENDF030H - IBERIA FLEET ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDF030H.
           05  ENDF-REC-TYPE        PIC X(2).
           05  ENDF-ENDORSEMENT-NO        PIC X(12).
           05  ENDF-FLEET-REF             PIC X(16).
           05  ENDF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ENDF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDF-CARGO-CLASS           PIC X(4).
           05  ENDF-PRIORITY              PIC S9(9) COMP.
           05  ENDF-CREATED-BY            PIC X(12).
           05  ENDF-INSURED-NAME          PIC X(60).
           05  ENDF-CANCELLED-FLAG        PIC X.
           05  ENDF-FILLER          PIC X(33).
