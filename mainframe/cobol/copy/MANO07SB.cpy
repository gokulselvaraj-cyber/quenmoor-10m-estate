      * ==================================================================
      * COPYBOOK : MANO07SB - GULF1OFFSHORE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANO07SB.
           05  MANO-REC-TYPE        PIC X(2).
           05  MANO-MANIFEST-NO           PIC X(12).
           05  MANO-OFFSHORE-REF          PIC X(10).
           05  MANO-CARGO-CLASS           PIC X(4).
           05  MANO-REMARKS               PIC X(120).
           05  MANO-LIEN-FLAG             PIC X.
           05  MANO-VESSEL-NAME           PIC X(40).
           05  MANO-CONTACT-EMAIL         PIC X(80).
           05  MANO-CREATED-TS            PIC X(26).
           05  MANO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  MANO-TREATY-REF            PIC X(12).
           05  MANO-LINE-COUNT            PIC S9(9) COMP.
           05  MANO-CANCELLED-FLAG        PIC X.
           05  MANO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANO-FILLER          PIC X(27).
