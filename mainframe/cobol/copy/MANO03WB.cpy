      * ==================================================================
      * COPYBOOK : MANO03WB - BALTIC OFFSHORE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANO03WB.
           05  MANO-REC-TYPE        PIC X(2).
           05  MANO-MANIFEST-NO           PIC X(12).
           05  MANO-OFFSHORE-REF          PIC X(12).
           05  MANO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  MANO-CURRENCY-CODE         PIC X(3).
           05  MANO-CANCELLED-FLAG        PIC X.
           05  MANO-TREATY-REF            PIC X(12).
           05  MANO-PORT-OF-LOADING       PIC X(5).
           05  MANO-REMARKS               PIC X(120).
           05  MANO-UPDATED-TS            PIC X(26).
           05  MANO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  MANO-STATUS-CODE           PIC X(3).
           05  MANO-PRIORITY              PIC S9(9) COMP.
           05  MANO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANO-FILLER          PIC X(27).
