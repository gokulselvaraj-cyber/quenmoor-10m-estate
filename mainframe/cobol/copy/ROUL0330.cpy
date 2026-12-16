      * ==================================================================
      * COPYBOOK : ROUL0330 - IBERIA LIABILITY ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUL0330.
           05  ROUL-REC-TYPE        PIC X(2).
           05  ROUL-ROUTE-NO              PIC X(12).
           05  ROUL-LIABILITY-REF         PIC X(10).
           05  ROUL-CANCELLED-FLAG        PIC X.
           05  ROUL-LIEN-FLAG             PIC X.
           05  ROUL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ROUL-CARGO-CLASS           PIC X(4).
           05  ROUL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ROUL-CREATED-TS            PIC X(26).
           05  ROUL-APPROVED-FLAG         PIC X.
           05  ROUL-SURVEYOR-REF          PIC X(12).
           05  ROUL-QUANTITY              PIC S9(9) COMP.
           05  ROUL-UPDATED-TS            PIC X(26).
           05  ROUL-FILLER          PIC X(28).
