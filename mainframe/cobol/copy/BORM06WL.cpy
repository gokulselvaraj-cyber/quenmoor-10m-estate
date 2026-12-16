      * ==================================================================
      * COPYBOOK : BORM06WL - NORDIC1MARINE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORM06WL.
           05  BORM-REC-TYPE        PIC X(2).
           05  BORM-BORDEREAU-NO          PIC X(12).
           05  BORM-MARINE-REF            PIC X(12).
           05  BORM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORM-BROKER-REF            PIC X(14).
           05  BORM-CREATED-TS            PIC X(26).
           05  BORM-COUNTRY-CODE          PIC X(2).
           05  BORM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BORM-CANCELLED-FLAG        PIC X.
           05  BORM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BORM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BORM-VESSEL-NAME           PIC X(40).
           05  BORM-UPDATED-TS            PIC X(26).
           05  BORM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORM-APPROVED-FLAG         PIC X.
           05  BORM-FILLER          PIC X(37).
