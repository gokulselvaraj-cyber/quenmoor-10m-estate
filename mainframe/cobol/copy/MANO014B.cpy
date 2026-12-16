      * ==================================================================
      * COPYBOOK : MANO014B - APAC OFFSHORE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANO014B.
           05  MANO-REC-TYPE        PIC X(2).
           05  MANO-MANIFEST-NO           PIC X(12).
           05  MANO-OFFSHORE-REF          PIC X(12).
           05  MANO-UPDATED-TS            PIC X(26).
           05  MANO-REMARKS               PIC X(120).
           05  MANO-BROKER-REF            PIC X(14).
           05  MANO-PRIORITY              PIC S9(9) COMP.
           05  MANO-CREATED-TS            PIC X(26).
           05  MANO-LINE-COUNT            PIC S9(9) COMP.
           05  MANO-TREATY-REF            PIC X(12).
           05  MANO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANO-APPROVED-FLAG         PIC X.
           05  MANO-FILLER          PIC X(27).
