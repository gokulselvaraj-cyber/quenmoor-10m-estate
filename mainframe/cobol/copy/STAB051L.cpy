      * ==================================================================
      * COPYBOOK : STAB051L - EMEA1BROKER STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAB051L.
           05  STAB-REC-TYPE        PIC X(2).
           05  STAB-STATEMENT-NO          PIC X(12).
           05  STAB-BROKER-REF            PIC X(12).
           05  STAB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAB-PORT-OF-DISCHARGE     PIC X(5).
           05  STAB-CURRENCY-CODE         PIC X(3).
           05  STAB-PORT-OF-LOADING       PIC X(5).
           05  STAB-PRIORITY              PIC S9(9) COMP.
           05  STAB-QUANTITY              PIC S9(9) COMP.
           05  STAB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  STAB-UPDATED-TS            PIC X(26).
           05  STAB-REMARKS               PIC X(120).
           05  STAB-FILLER          PIC X(25).
