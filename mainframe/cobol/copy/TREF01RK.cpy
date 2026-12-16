      * ==================================================================
      * COPYBOOK : TREF01RK - AMER FLEET TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREF01RK.
           05  TREF-REC-TYPE        PIC X(2).
           05  TREF-TREATY-NO             PIC X(12).
           05  TREF-FLEET-REF             PIC X(12).
           05  TREF-SURVEYOR-REF          PIC X(12).
           05  TREF-CREATED-TS            PIC X(26).
           05  TREF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TREF-REMARKS               PIC X(120).
           05  TREF-PERIL-CODE            PIC X(4).
           05  TREF-UPDATED-TS            PIC X(26).
           05  TREF-APPROVED-FLAG         PIC X.
           05  TREF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREF-PORT-OF-LOADING       PIC X(5).
           05  TREF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TREF-CANCELLED-FLAG        PIC X.
           05  TREF-FILLER          PIC X(24).
