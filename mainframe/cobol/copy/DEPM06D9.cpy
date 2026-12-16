      * ==================================================================
      * COPYBOOK : DEPM06D9 - AMER1MARINE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPM06D9.
           05  DEPM-REC-TYPE        PIC X(2).
           05  DEPM-DEPOT-NO              PIC X(12).
           05  DEPM-MARINE-REF            PIC X(16).
           05  DEPM-CONTACT-EMAIL         PIC X(80).
           05  DEPM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEPM-CANCELLED-FLAG        PIC X.
           05  DEPM-PORT-OF-LOADING       PIC X(5).
           05  DEPM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEPM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEPM-CREATED-TS            PIC X(26).
           05  DEPM-VOYAGE-REF            PIC X(16).
           05  DEPM-FILLER          PIC X(37).
