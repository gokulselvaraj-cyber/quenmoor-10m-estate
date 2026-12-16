      * ==================================================================
      * COPYBOOK : LIMM07TE - GULF1MARINE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMM07TE.
           05  LIMM-REC-TYPE        PIC X(2).
           05  LIMM-LIMIT-NO              PIC X(12).
           05  LIMM-MARINE-REF            PIC X(16).
           05  LIMM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIMM-CURRENCY-CODE         PIC X(3).
           05  LIMM-VOYAGE-REF            PIC X(16).
           05  LIMM-CANCELLED-FLAG        PIC X.
           05  LIMM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LIMM-PORT-OF-DISCHARGE     PIC X(5).
           05  LIMM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LIMM-QUANTITY              PIC S9(9) COMP.
           05  LIMM-LIEN-FLAG             PIC X.
           05  LIMM-FILLER          PIC X(18).
