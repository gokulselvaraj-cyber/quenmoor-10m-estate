      * ==================================================================
      * COPYBOOK : DEPM0319 - IBERIA MARINE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPM0319.
           05  DEPM-REC-TYPE        PIC X(2).
           05  DEPM-DEPOT-NO              PIC X(12).
           05  DEPM-MARINE-REF            PIC X(16).
           05  DEPM-PRIORITY              PIC S9(9) COMP.
           05  DEPM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEPM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEPM-PERIL-CODE            PIC X(4).
           05  DEPM-CREATED-TS            PIC X(26).
           05  DEPM-UPDATED-TS            PIC X(26).
           05  DEPM-FILLER          PIC X(37).
