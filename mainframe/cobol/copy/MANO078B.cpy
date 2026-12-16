      * ==================================================================
      * COPYBOOK : MANO078B - IBERIA1OFFSHORE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANO078B.
           05  MANO-REC-TYPE        PIC X(2).
           05  MANO-MANIFEST-NO           PIC X(12).
           05  MANO-OFFSHORE-REF          PIC X(12).
           05  MANO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  MANO-REMARKS               PIC X(120).
           05  MANO-APPROVED-FLAG         PIC X.
           05  MANO-PORT-OF-LOADING       PIC X(5).
           05  MANO-CREATED-BY            PIC X(12).
           05  MANO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  MANO-CARGO-CLASS           PIC X(4).
           05  MANO-PERIL-CODE            PIC X(4).
           05  MANO-COUNTRY-CODE          PIC X(2).
           05  MANO-LINE-COUNT            PIC S9(9) COMP.
           05  MANO-FILLER          PIC X(27).
