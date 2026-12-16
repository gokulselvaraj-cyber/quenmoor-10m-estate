      * ==================================================================
      * COPYBOOK : MANO03CB - GULF OFFSHORE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANO03CB.
           05  MANO-REC-TYPE        PIC X(2).
           05  MANO-MANIFEST-NO           PIC X(12).
           05  MANO-OFFSHORE-REF          PIC X(10).
           05  MANO-TREATY-REF            PIC X(12).
           05  MANO-LINE-COUNT            PIC S9(9) COMP.
           05  MANO-PERIL-CODE            PIC X(4).
           05  MANO-PRIORITY              PIC S9(9) COMP.
           05  MANO-CREATED-TS            PIC X(26).
           05  MANO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANO-CREATED-BY            PIC X(12).
           05  MANO-CURRENCY-CODE         PIC X(3).
           05  MANO-FILLER          PIC X(27).
