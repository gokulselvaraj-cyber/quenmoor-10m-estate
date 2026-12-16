      * ==================================================================
      * COPYBOOK : LEDO07PD - IBERIA1OFFSHORE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDO07PD.
           05  LEDO-REC-TYPE        PIC X(2).
           05  LEDO-LEDGER-NO             PIC X(12).
           05  LEDO-OFFSHORE-REF          PIC X(10).
           05  LEDO-BROKER-REF            PIC X(14).
           05  LEDO-VESSEL-NAME           PIC X(40).
           05  LEDO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LEDO-PRIORITY              PIC S9(9) COMP.
           05  LEDO-LINE-COUNT            PIC S9(9) COMP.
           05  LEDO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LEDO-CREATED-TS            PIC X(26).
           05  LEDO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDO-FILLER          PIC X(17).
