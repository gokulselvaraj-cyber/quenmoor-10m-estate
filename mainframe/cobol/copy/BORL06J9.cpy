      * ==================================================================
      * COPYBOOK : BORL06J9 - AMER1LIABILITY BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORL06J9.
           05  BORL-REC-TYPE        PIC X(2).
           05  BORL-BORDEREAU-NO          PIC X(12).
           05  BORL-LIABILITY-REF         PIC X(10).
           05  BORL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORL-STATUS-CODE           PIC X(3).
           05  BORL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORL-PORT-OF-LOADING       PIC X(5).
           05  BORL-PORT-OF-DISCHARGE     PIC X(5).
           05  BORL-APPROVED-FLAG         PIC X.
           05  BORL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BORL-FILLER          PIC X(37).
