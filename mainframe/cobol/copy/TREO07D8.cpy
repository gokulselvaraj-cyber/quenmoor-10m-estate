      * ==================================================================
      * COPYBOOK : TREO07D8 - IBERIA1OFFSHORE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREO07D8.
           05  TREO-REC-TYPE        PIC X(2).
           05  TREO-TREATY-NO             PIC X(12).
           05  TREO-OFFSHORE-REF          PIC X(10).
           05  TREO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TREO-VESSEL-NAME           PIC X(40).
           05  TREO-CURRENCY-CODE         PIC X(3).
           05  TREO-BROKER-REF            PIC X(14).
           05  TREO-TREATY-REF            PIC X(12).
           05  TREO-VOYAGE-REF            PIC X(16).
           05  TREO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TREO-UPDATED-TS            PIC X(26).
           05  TREO-LINE-COUNT            PIC S9(9) COMP.
           05  TREO-PORT-OF-LOADING       PIC X(5).
           05  TREO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TREO-PERIL-CODE            PIC X(4).
           05  TREO-FILLER          PIC X(36).
