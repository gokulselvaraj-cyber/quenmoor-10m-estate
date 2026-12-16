      * ==================================================================
      * COPYBOOK : ROUB0240 - AMER BROKER ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUB0240.
           05  ROUB-REC-TYPE        PIC X(2).
           05  ROUB-ROUTE-NO              PIC X(12).
           05  ROUB-BROKER-REF            PIC X(16).
           05  ROUB-PERIL-CODE            PIC X(4).
           05  ROUB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUB-VOYAGE-REF            PIC X(16).
           05  ROUB-LINE-COUNT            PIC S9(9) COMP.
           05  ROUB-CANCELLED-FLAG        PIC X.
           05  ROUB-PORT-OF-LOADING       PIC X(5).
           05  ROUB-UPDATED-TS            PIC X(26).
           05  ROUB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUB-QUANTITY              PIC S9(9) COMP.
           05  ROUB-FILLER          PIC X(16).
