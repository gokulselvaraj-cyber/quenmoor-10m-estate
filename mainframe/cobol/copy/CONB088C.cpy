      * ==================================================================
      * COPYBOOK : CONB088C - GULF1BROKER CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONB088C.
           05  CONB-REC-TYPE        PIC X(2).
           05  CONB-CONDITION-NO          PIC X(12).
           05  CONB-BROKER-REF            PIC X(10).
           05  CONB-INSURED-NAME          PIC X(60).
           05  CONB-REMARKS               PIC X(120).
           05  CONB-CREATED-BY            PIC X(12).
           05  CONB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONB-STATUS-CODE           PIC X(3).
           05  CONB-CREATED-TS            PIC X(26).
           05  CONB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONB-FILLER          PIC X(28).
