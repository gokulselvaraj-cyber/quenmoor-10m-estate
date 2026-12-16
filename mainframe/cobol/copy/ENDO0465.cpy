      * ==================================================================
      * COPYBOOK : ENDO0465 - BALTIC OFFSHORE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDO0465.
           05  ENDO-REC-TYPE        PIC X(2).
           05  ENDO-ENDORSEMENT-NO        PIC X(12).
           05  ENDO-OFFSHORE-REF          PIC X(10).
           05  ENDO-CREATED-TS            PIC X(26).
           05  ENDO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ENDO-VESSEL-NAME           PIC X(40).
           05  ENDO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ENDO-PRIORITY              PIC S9(9) COMP.
           05  ENDO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDO-PORT-OF-LOADING       PIC X(5).
           05  ENDO-CANCELLED-FLAG        PIC X.
           05  ENDO-FILLER          PIC X(21).
