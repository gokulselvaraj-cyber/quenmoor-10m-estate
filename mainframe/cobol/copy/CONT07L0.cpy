      * ==================================================================
      * COPYBOOK : CONT07L0 - IBERIA1TRANSIT CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONT07L0.
           05  CONT-REC-TYPE        PIC X(2).
           05  CONT-CONDITION-NO          PIC X(12).
           05  CONT-TRANSIT-REF           PIC X(12).
           05  CONT-CREATED-BY            PIC X(12).
           05  CONT-PORT-OF-LOADING       PIC X(5).
           05  CONT-QUANTITY              PIC S9(9) COMP.
           05  CONT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONT-UPDATED-TS            PIC X(26).
           05  CONT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONT-BROKER-REF            PIC X(14).
           05  CONT-FILLER          PIC X(28).
