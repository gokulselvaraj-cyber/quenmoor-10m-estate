      * ==================================================================
      * COPYBOOK : WARL00WZ - EMEA LIABILITY WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARL00WZ.
           05  WARL-REC-TYPE        PIC X(2).
           05  WARL-WARRANTY-NO           PIC X(12).
           05  WARL-LIABILITY-REF         PIC X(12).
           05  WARL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  WARL-PORT-OF-DISCHARGE     PIC X(5).
           05  WARL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  WARL-VOYAGE-REF            PIC X(16).
           05  WARL-PORT-OF-LOADING       PIC X(5).
           05  WARL-QUANTITY              PIC S9(9) COMP.
           05  WARL-UPDATED-TS            PIC X(26).
           05  WARL-FILLER          PIC X(27).
