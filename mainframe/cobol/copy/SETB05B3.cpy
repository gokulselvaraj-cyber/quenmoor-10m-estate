      * ==================================================================
      * COPYBOOK : SETB05B3 - EMEA1BROKER SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETB05B3.
           05  SETB-REC-TYPE        PIC X(2).
           05  SETB-SETTLEMENT-NO         PIC X(12).
           05  SETB-BROKER-REF            PIC X(12).
           05  SETB-INSURED-NAME          PIC X(60).
           05  SETB-CREATED-TS            PIC X(26).
           05  SETB-PORT-OF-DISCHARGE     PIC X(5).
           05  SETB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SETB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SETB-QUANTITY              PIC S9(9) COMP.
           05  SETB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETB-SURVEYOR-REF          PIC X(12).
           05  SETB-LIEN-FLAG             PIC X.
           05  SETB-FILLER          PIC X(31).
