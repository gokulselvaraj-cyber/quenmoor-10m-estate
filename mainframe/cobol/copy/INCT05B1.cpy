      * ==================================================================
      * COPYBOOK : INCT05B1 - EMEA1TRANSIT INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCT05B1.
           05  INCT-REC-TYPE        PIC X(2).
           05  INCT-INCIDENT-NO           PIC X(12).
           05  INCT-TRANSIT-REF           PIC X(12).
           05  INCT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INCT-REMARKS               PIC X(120).
           05  INCT-CURRENCY-CODE         PIC X(3).
           05  INCT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCT-CANCELLED-FLAG        PIC X.
           05  INCT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCT-VOYAGE-REF            PIC X(16).
           05  INCT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCT-FILLER          PIC X(29).
