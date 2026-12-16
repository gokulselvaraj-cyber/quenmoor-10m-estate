      * ==================================================================
      * COPYBOOK : WARB061Z - APAC1BROKER WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARB061Z.
           05  WARB-REC-TYPE        PIC X(2).
           05  WARB-WARRANTY-NO           PIC X(12).
           05  WARB-BROKER-REF            PIC X(12).
           05  WARB-VOYAGE-REF            PIC X(16).
           05  WARB-CURRENCY-CODE         PIC X(3).
           05  WARB-PORT-OF-LOADING       PIC X(5).
           05  WARB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  WARB-UPDATED-TS            PIC X(26).
           05  WARB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  WARB-TREATY-REF            PIC X(12).
           05  WARB-FILLER          PIC X(39).
