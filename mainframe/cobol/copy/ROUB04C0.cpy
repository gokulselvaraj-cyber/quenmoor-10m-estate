      * ==================================================================
      * COPYBOOK : ROUB04C0 - BALTIC BROKER ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUB04C0.
           05  ROUB-REC-TYPE        PIC X(2).
           05  ROUB-ROUTE-NO              PIC X(12).
           05  ROUB-BROKER-REF            PIC X(16).
           05  ROUB-INSURED-NAME          PIC X(60).
           05  ROUB-PRIORITY              PIC S9(9) COMP.
           05  ROUB-CREATED-TS            PIC X(26).
           05  ROUB-PORT-OF-DISCHARGE     PIC X(5).
           05  ROUB-LIEN-FLAG             PIC X.
           05  ROUB-PERIL-CODE            PIC X(4).
           05  ROUB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ROUB-CONTACT-EMAIL         PIC X(80).
           05  ROUB-CURRENCY-CODE         PIC X(3).
           05  ROUB-REMARKS               PIC X(120).
           05  ROUB-APPROVED-FLAG         PIC X.
           05  ROUB-CREATED-BY            PIC X(12).
           05  ROUB-FILLER          PIC X(16).
