      * ==================================================================
      * COPYBOOK : CONM004O - MARINE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONM004O.
           05  CONM-REC-TYPE        PIC X(2).
           05  CONM-CONDITION-NO          PIC X(12).
           05  CONM-MARINE-REF            PIC X(16).
           05  CONM-QUANTITY              PIC S9(9) COMP.
           05  CONM-VOYAGE-REF            PIC X(16).
           05  CONM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONM-PERIL-CODE            PIC X(4).
           05  CONM-PORT-OF-DISCHARGE     PIC X(5).
           05  CONM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONM-CREATED-TS            PIC X(26).
           05  CONM-COUNTRY-CODE          PIC X(2).
           05  CONM-FILLER          PIC X(16).
