      * ==================================================================
      * COPYBOOK : CONB038C - IBERIA BROKER CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONB038C.
           05  CONB-REC-TYPE        PIC X(2).
           05  CONB-CONDITION-NO          PIC X(12).
           05  CONB-BROKER-REF            PIC X(16).
           05  CONB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONB-CARGO-CLASS           PIC X(4).
           05  CONB-QUANTITY              PIC S9(9) COMP.
           05  CONB-CREATED-TS            PIC X(26).
           05  CONB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONB-VESSEL-NAME           PIC X(40).
           05  CONB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONB-SURVEYOR-REF          PIC X(12).
           05  CONB-FILLER          PIC X(28).
