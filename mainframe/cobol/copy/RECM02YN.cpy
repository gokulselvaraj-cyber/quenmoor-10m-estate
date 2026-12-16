      * ==================================================================
      * COPYBOOK : RECM02YN - IBERIA MARINE RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECM02YN.
           05  RECM-REC-TYPE        PIC X(2).
           05  RECM-RECONCILIATION-NO     PIC X(12).
           05  RECM-MARINE-REF            PIC X(10).
           05  RECM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECM-REMARKS               PIC X(120).
           05  RECM-CREATED-BY            PIC X(12).
           05  RECM-LINE-COUNT            PIC S9(9) COMP.
           05  RECM-PORT-OF-LOADING       PIC X(5).
           05  RECM-CREATED-TS            PIC X(26).
           05  RECM-FILLER          PIC X(39).
