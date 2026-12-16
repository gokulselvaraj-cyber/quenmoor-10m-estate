      * ==================================================================
      * COPYBOOK : CARO07DW - IBERIA1OFFSHORE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARO07DW.
           05  CARO-REC-TYPE        PIC X(2).
           05  CARO-CARRIER-NO            PIC X(12).
           05  CARO-OFFSHORE-REF          PIC X(10).
           05  CARO-BROKER-REF            PIC X(14).
           05  CARO-LINE-COUNT            PIC S9(9) COMP.
           05  CARO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CARO-TREATY-REF            PIC X(12).
           05  CARO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CARO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CARO-APPROVED-FLAG         PIC X.
           05  CARO-FILLER          PIC X(36).
