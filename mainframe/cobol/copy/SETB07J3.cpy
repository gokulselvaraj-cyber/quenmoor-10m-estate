      * ==================================================================
      * COPYBOOK : SETB07J3 - IBERIA1BROKER SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETB07J3.
           05  SETB-REC-TYPE        PIC X(2).
           05  SETB-SETTLEMENT-NO         PIC X(12).
           05  SETB-BROKER-REF            PIC X(16).
           05  SETB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SETB-APPROVED-FLAG         PIC X.
           05  SETB-STATUS-CODE           PIC X(3).
           05  SETB-UPDATED-TS            PIC X(26).
           05  SETB-SURVEYOR-REF          PIC X(12).
           05  SETB-CANCELLED-FLAG        PIC X.
           05  SETB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETB-INSURED-NAME          PIC X(60).
           05  SETB-FILLER          PIC X(31).
