      * ==================================================================
      * COPYBOOK : SALL01JL - APAC LIABILITY SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALL01JL.
           05  SALL-REC-TYPE        PIC X(2).
           05  SALL-SALVAGE-NO            PIC X(12).
           05  SALL-LIABILITY-REF         PIC X(10).
           05  SALL-CREATED-TS            PIC X(26).
           05  SALL-VESSEL-NAME           PIC X(40).
           05  SALL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SALL-TREATY-REF            PIC X(12).
           05  SALL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SALL-STATUS-CODE           PIC X(3).
           05  SALL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALL-PERIL-CODE            PIC X(4).
           05  SALL-CARGO-CLASS           PIC X(4).
           05  SALL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SALL-APPROVED-FLAG         PIC X.
           05  SALL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SALL-FILLER          PIC X(25).
