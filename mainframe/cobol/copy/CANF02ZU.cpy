      * ==================================================================
      * COPYBOOK : CANF02ZU - IBERIA FLEET CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANF02ZU.
           05  CANF-REC-TYPE        PIC X(2).
           05  CANF-CANCELLATION-NO       PIC X(12).
           05  CANF-FLEET-REF             PIC X(10).
           05  CANF-LINE-COUNT            PIC S9(9) COMP.
           05  CANF-LIEN-FLAG             PIC X.
           05  CANF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CANF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CANF-CREATED-TS            PIC X(26).
           05  CANF-CANCELLED-FLAG        PIC X.
           05  CANF-FILLER          PIC X(34).
