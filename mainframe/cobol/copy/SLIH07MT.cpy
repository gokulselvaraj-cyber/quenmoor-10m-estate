      * ==================================================================
      * COPYBOOK : SLIH07MT - IBERIA1HULL SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIH07MT.
           05  SLIH-REC-TYPE        PIC X(2).
           05  SLIH-SLIP-NO               PIC X(12).
           05  SLIH-HULL-REF              PIC X(12).
           05  SLIH-CREATED-TS            PIC X(26).
           05  SLIH-VESSEL-NAME           PIC X(40).
           05  SLIH-PRIORITY              PIC S9(9) COMP.
           05  SLIH-CANCELLED-FLAG        PIC X.
           05  SLIH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SLIH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SLIH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SLIH-STATUS-CODE           PIC X(3).
           05  SLIH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SLIH-LINE-COUNT            PIC S9(9) COMP.
           05  SLIH-FILLER          PIC X(21).
