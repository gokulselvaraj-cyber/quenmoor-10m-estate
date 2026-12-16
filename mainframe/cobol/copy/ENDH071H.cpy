      * ==================================================================
      * COPYBOOK : ENDH071H - NORDIC1HULL ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDH071H.
           05  ENDH-REC-TYPE        PIC X(2).
           05  ENDH-ENDORSEMENT-NO        PIC X(12).
           05  ENDH-HULL-REF              PIC X(10).
           05  ENDH-PORT-OF-DISCHARGE     PIC X(5).
           05  ENDH-STATUS-CODE           PIC X(3).
           05  ENDH-CANCELLED-FLAG        PIC X.
           05  ENDH-CARGO-CLASS           PIC X(4).
           05  ENDH-CREATED-TS            PIC X(26).
           05  ENDH-SURVEYOR-REF          PIC X(12).
           05  ENDH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDH-FILLER          PIC X(21).
