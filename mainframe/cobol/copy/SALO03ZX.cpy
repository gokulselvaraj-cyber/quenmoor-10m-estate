      * ==================================================================
      * COPYBOOK : SALO03ZX - BALTIC OFFSHORE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALO03ZX.
           05  SALO-REC-TYPE        PIC X(2).
           05  SALO-SALVAGE-NO            PIC X(12).
           05  SALO-OFFSHORE-REF          PIC X(12).
           05  SALO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SALO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SALO-INSURED-NAME          PIC X(60).
           05  SALO-VOYAGE-REF            PIC X(16).
           05  SALO-PORT-OF-LOADING       PIC X(5).
           05  SALO-REMARKS               PIC X(120).
           05  SALO-CURRENCY-CODE         PIC X(3).
           05  SALO-CREATED-TS            PIC X(26).
           05  SALO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SALO-FILLER          PIC X(37).
