      * ==================================================================
      * COPYBOOK : HOLB061N - APAC1BROKER HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLB061N.
           05  HOLB-REC-TYPE        PIC X(2).
           05  HOLB-HOLD-NO               PIC X(12).
           05  HOLB-BROKER-REF            PIC X(10).
           05  HOLB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  HOLB-COUNTRY-CODE          PIC X(2).
           05  HOLB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  HOLB-PORT-OF-DISCHARGE     PIC X(5).
           05  HOLB-UPDATED-TS            PIC X(26).
           05  HOLB-PERIL-CODE            PIC X(4).
           05  HOLB-FILLER          PIC X(27).
