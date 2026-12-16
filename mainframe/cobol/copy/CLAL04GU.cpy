      * ==================================================================
      * COPYBOOK : CLAL04GU - LEVANT LIABILITY CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAL04GU.
           05  CLAL-REC-TYPE        PIC X(2).
           05  CLAL-CLAUSE-NO             PIC X(12).
           05  CLAL-LIABILITY-REF         PIC X(10).
           05  CLAL-APPROVED-FLAG         PIC X.
           05  CLAL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAL-CARGO-CLASS           PIC X(4).
           05  CLAL-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAL-STATUS-CODE           PIC X(3).
           05  CLAL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAL-PRIORITY              PIC S9(9) COMP.
           05  CLAL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAL-CANCELLED-FLAG        PIC X.
           05  CLAL-FILLER          PIC X(22).
