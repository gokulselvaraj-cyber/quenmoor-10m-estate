      * ==================================================================
      * COPYBOOK : BINB059S - EMEA1BROKER BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINB059S.
           05  BINB-REC-TYPE        PIC X(2).
           05  BINB-BINDER-NO             PIC X(12).
           05  BINB-BROKER-REF            PIC X(10).
           05  BINB-VESSEL-NAME           PIC X(40).
           05  BINB-REMARKS               PIC X(120).
           05  BINB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BINB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BINB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BINB-CREATED-BY            PIC X(12).
           05  BINB-APPROVED-FLAG         PIC X.
           05  BINB-STATUS-CODE           PIC X(3).
           05  BINB-FILLER          PIC X(32).
