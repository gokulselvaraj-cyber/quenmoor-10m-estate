      * ==================================================================
      * COPYBOOK : EXPT075X - NORDIC1TRANSIT EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPT075X.
           05  EXPT-REC-TYPE        PIC X(2).
           05  EXPT-EXPOSURE-NO           PIC X(12).
           05  EXPT-TRANSIT-REF           PIC X(16).
           05  EXPT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPT-CARGO-CLASS           PIC X(4).
           05  EXPT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPT-PRIORITY              PIC S9(9) COMP.
           05  EXPT-BROKER-REF            PIC X(14).
           05  EXPT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXPT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXPT-FILLER          PIC X(37).
