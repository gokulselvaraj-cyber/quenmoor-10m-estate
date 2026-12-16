      * ==================================================================
      * COPYBOOK : VESM0521 - EMEA1MARINE VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESM0521.
           05  VESM-REC-TYPE        PIC X(2).
           05  VESM-VESSEL-NO             PIC X(12).
           05  VESM-MARINE-REF            PIC X(10).
           05  VESM-PORT-OF-DISCHARGE     PIC X(5).
           05  VESM-VESSEL-NAME           PIC X(40).
           05  VESM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VESM-VOYAGE-REF            PIC X(16).
           05  VESM-PORT-OF-LOADING       PIC X(5).
           05  VESM-PERIL-CODE            PIC X(4).
           05  VESM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VESM-TREATY-REF            PIC X(12).
           05  VESM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VESM-FILLER          PIC X(17).
