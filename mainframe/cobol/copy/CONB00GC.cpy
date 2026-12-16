      * ==================================================================
      * COPYBOOK : CONB00GC - BROKER CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONB00GC.
           05  CONB-REC-TYPE        PIC X(2).
           05  CONB-CONDITION-NO          PIC X(12).
           05  CONB-BROKER-REF            PIC X(12).
           05  CONB-COUNTRY-CODE          PIC X(2).
           05  CONB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONB-CANCELLED-FLAG        PIC X.
           05  CONB-PRIORITY              PIC S9(9) COMP.
           05  CONB-UPDATED-TS            PIC X(26).
           05  CONB-CREATED-BY            PIC X(12).
           05  CONB-LIEN-FLAG             PIC X.
           05  CONB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONB-FILLER          PIC X(28).
