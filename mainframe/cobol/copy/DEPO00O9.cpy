      * ==================================================================
      * COPYBOOK : DEPO00O9 - EMEA OFFSHORE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPO00O9.
           05  DEPO-REC-TYPE        PIC X(2).
           05  DEPO-DEPOT-NO              PIC X(12).
           05  DEPO-OFFSHORE-REF          PIC X(16).
           05  DEPO-STATUS-CODE           PIC X(3).
           05  DEPO-LINE-COUNT            PIC S9(9) COMP.
           05  DEPO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEPO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEPO-BROKER-REF            PIC X(14).
           05  DEPO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEPO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEPO-FILLER          PIC X(25).
