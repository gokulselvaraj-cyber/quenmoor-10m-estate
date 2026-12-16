      * ==================================================================
      * COPYBOOK : CANO04PI - LEVANT OFFSHORE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANO04PI.
           05  CANO-REC-TYPE        PIC X(2).
           05  CANO-CANCELLATION-NO       PIC X(12).
           05  CANO-OFFSHORE-REF          PIC X(12).
           05  CANO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANO-QUANTITY              PIC S9(9) COMP.
           05  CANO-EFFECTIVE-DATE        PIC 9(8).
           05  CANO-EFFECTIVE-DATE-R REDEFINES CANO-EFFECTIVE-DATE.
               10  CANO-YYYY  PIC 9(4).
               10  CANO-MM    PIC 99.
               10  CANO-DD    PIC 99.
           05  CANO-PORT-OF-DISCHARGE     PIC X(5).
           05  CANO-PERIL-CODE            PIC X(4).
           05  CANO-FILLER          PIC X(22).
