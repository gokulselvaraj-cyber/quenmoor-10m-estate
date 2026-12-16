      * ==================================================================
      * COPYBOOK : ENDO07I5 - IBERIA1OFFSHORE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDO07I5.
           05  ENDO-REC-TYPE        PIC X(2).
           05  ENDO-ENDORSEMENT-NO        PIC X(12).
           05  ENDO-OFFSHORE-REF          PIC X(12).
           05  ENDO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ENDO-TREATY-REF            PIC X(12).
           05  ENDO-APPROVED-FLAG         PIC X.
           05  ENDO-LIEN-FLAG             PIC X.
           05  ENDO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDO-CURRENCY-CODE         PIC X(3).
           05  ENDO-PORT-OF-DISCHARGE     PIC X(5).
           05  ENDO-CREATED-TS            PIC X(26).
           05  ENDO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ENDO-SURVEYOR-REF          PIC X(12).
           05  ENDO-BROKER-REF            PIC X(14).
           05  ENDO-VOYAGE-REF            PIC X(16).
           05  ENDO-FILLER          PIC X(21).
