      * ==================================================================
      * COPYBOOK : PORM050E - EMEA1MARINE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORM050E.
           05  PORM-REC-TYPE        PIC X(2).
           05  PORM-PORT-NO               PIC X(12).
           05  PORM-MARINE-REF            PIC X(10).
           05  PORM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORM-BROKER-REF            PIC X(14).
           05  PORM-CREATED-TS            PIC X(26).
           05  PORM-CURRENCY-CODE         PIC X(3).
           05  PORM-PORT-OF-DISCHARGE     PIC X(5).
           05  PORM-CANCELLED-FLAG        PIC X.
           05  PORM-PERIL-CODE            PIC X(4).
           05  PORM-REMARKS               PIC X(120).
           05  PORM-CONTACT-EMAIL         PIC X(80).
           05  PORM-FILLER          PIC X(30).
