      * ==================================================================
      * COPYBOOK : LINM072U - NORDIC1MARINE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINM072U.
           05  LINM-REC-TYPE        PIC X(2).
           05  LINM-LINESLIP-NO           PIC X(12).
           05  LINM-MARINE-REF            PIC X(12).
           05  LINM-PORT-OF-LOADING       PIC X(5).
           05  LINM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINM-CURRENCY-CODE         PIC X(3).
           05  LINM-STATUS-CODE           PIC X(3).
           05  LINM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LINM-BROKER-REF            PIC X(14).
           05  LINM-LINE-COUNT            PIC S9(9) COMP.
           05  LINM-PORT-OF-DISCHARGE     PIC X(5).
           05  LINM-CREATED-TS            PIC X(26).
           05  LINM-FILLER          PIC X(22).
