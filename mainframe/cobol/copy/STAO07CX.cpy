      * ==================================================================
      * COPYBOOK : STAO07CX - IBERIA1OFFSHORE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAO07CX.
           05  STAO-REC-TYPE        PIC X(2).
           05  STAO-STATEMENT-NO          PIC X(12).
           05  STAO-OFFSHORE-REF          PIC X(16).
           05  STAO-SURVEYOR-REF          PIC X(12).
           05  STAO-INSURED-NAME          PIC X(60).
           05  STAO-PORT-OF-DISCHARGE     PIC X(5).
           05  STAO-TREATY-REF            PIC X(12).
           05  STAO-REMARKS               PIC X(120).
           05  STAO-LINE-COUNT            PIC S9(9) COMP.
           05  STAO-APPROVED-FLAG         PIC X.
           05  STAO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAO-PERIL-CODE            PIC X(4).
           05  STAO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  STAO-PORT-OF-LOADING       PIC X(5).
           05  STAO-CREATED-TS            PIC X(26).
           05  STAO-FILLER          PIC X(25).
