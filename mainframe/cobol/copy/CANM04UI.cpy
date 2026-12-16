      * ==================================================================
      * COPYBOOK : CANM04UI - LEVANT MARINE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANM04UI.
           05  CANM-REC-TYPE        PIC X(2).
           05  CANM-CANCELLATION-NO       PIC X(12).
           05  CANM-MARINE-REF            PIC X(16).
           05  CANM-PORT-OF-DISCHARGE     PIC X(5).
           05  CANM-LINE-COUNT            PIC S9(9) COMP.
           05  CANM-PERIL-CODE            PIC X(4).
           05  CANM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANM-PORT-OF-LOADING       PIC X(5).
           05  CANM-VESSEL-NAME           PIC X(40).
           05  CANM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANM-STATUS-CODE           PIC X(3).
           05  CANM-FILLER          PIC X(34).
