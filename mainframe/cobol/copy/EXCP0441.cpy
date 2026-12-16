      * ==================================================================
      * COPYBOOK : EXCP0441 - BALTIC PROJECT EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCP0441.
           05  EXCP-REC-TYPE        PIC X(2).
           05  EXCP-EXCLUSION-NO          PIC X(12).
           05  EXCP-PROJECT-REF           PIC X(12).
           05  EXCP-CREATED-TS            PIC X(26).
           05  EXCP-BROKER-REF            PIC X(14).
           05  EXCP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCP-REMARKS               PIC X(120).
           05  EXCP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCP-TREATY-REF            PIC X(12).
           05  EXCP-VOYAGE-REF            PIC X(16).
           05  EXCP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCP-APPROVED-FLAG         PIC X.
           05  EXCP-FILLER          PIC X(17).
