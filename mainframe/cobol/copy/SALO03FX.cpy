      * ==================================================================
      * COPYBOOK : SALO03FX - GULF OFFSHORE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALO03FX.
           05  SALO-REC-TYPE        PIC X(2).
           05  SALO-SALVAGE-NO            PIC X(12).
           05  SALO-OFFSHORE-REF          PIC X(10).
           05  SALO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SALO-PORT-OF-LOADING       PIC X(5).
           05  SALO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SALO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALO-TREATY-REF            PIC X(12).
           05  SALO-COUNTRY-CODE          PIC X(2).
           05  SALO-APPROVED-FLAG         PIC X.
           05  SALO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SALO-FILLER          PIC X(37).
