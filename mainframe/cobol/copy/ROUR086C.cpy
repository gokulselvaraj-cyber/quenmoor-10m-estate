      * ==================================================================
      * COPYBOOK : ROUR086C - GULF1REINSURANCE ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUR086C.
           05  ROUR-REC-TYPE        PIC X(2).
           05  ROUR-ROUTE-NO              PIC X(12).
           05  ROUR-REINSURANCE-REF       PIC X(10).
           05  ROUR-BROKER-REF            PIC X(14).
           05  ROUR-LINE-COUNT            PIC S9(9) COMP.
           05  ROUR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ROUR-VESSEL-NAME           PIC X(40).
           05  ROUR-EXPIRY-DATE           PIC 9(8).
           05  ROUR-EXPIRY-DATE-R REDEFINES ROUR-EXPIRY-DATE.
               10  ROUR-YYYY  PIC 9(4).
               10  ROUR-MM    PIC 99.
               10  ROUR-DD    PIC 99.
           05  ROUR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ROUR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ROUR-INSURED-NAME          PIC X(60).
           05  ROUR-REMARKS               PIC X(120).
           05  ROUR-SURVEYOR-REF          PIC X(12).
           05  ROUR-FILLER          PIC X(28).
