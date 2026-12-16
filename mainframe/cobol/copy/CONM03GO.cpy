      * ==================================================================
      * COPYBOOK : CONM03GO - GULF MARINE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONM03GO.
           05  CONM-REC-TYPE        PIC X(2).
           05  CONM-CONDITION-NO          PIC X(12).
           05  CONM-MARINE-REF            PIC X(10).
           05  CONM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONM-CANCELLED-FLAG        PIC X.
           05  CONM-BROKER-REF            PIC X(14).
           05  CONM-QUANTITY              PIC S9(9) COMP.
           05  CONM-COUNTRY-CODE          PIC X(2).
           05  CONM-CURRENCY-CODE         PIC X(3).
           05  CONM-VESSEL-NAME           PIC X(40).
           05  CONM-FILLER          PIC X(16).
