      * ==================================================================
      * COPYBOOK : WARB089Z - GULF1BROKER WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARB089Z.
           05  WARB-REC-TYPE        PIC X(2).
           05  WARB-WARRANTY-NO           PIC X(12).
           05  WARB-BROKER-REF            PIC X(16).
           05  WARB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  WARB-COUNTRY-CODE          PIC X(2).
           05  WARB-PORT-OF-DISCHARGE     PIC X(5).
           05  WARB-PERIL-CODE            PIC X(4).
           05  WARB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  WARB-CANCELLED-FLAG        PIC X.
           05  WARB-TREATY-REF            PIC X(12).
           05  WARB-FILLER          PIC X(39).
