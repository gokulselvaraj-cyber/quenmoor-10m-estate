      * ==================================================================
      * COPYBOOK : EXPT03TX - GULF TRANSIT EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPT03TX.
           05  EXPT-REC-TYPE        PIC X(2).
           05  EXPT-EXPOSURE-NO           PIC X(12).
           05  EXPT-TRANSIT-REF           PIC X(10).
           05  EXPT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXPT-LINE-COUNT            PIC S9(9) COMP.
           05  EXPT-PORT-OF-LOADING       PIC X(5).
           05  EXPT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPT-SETTLEMENT-DATE       PIC 9(8).
           05  EXPT-SETTLEMENT-DATE-R REDEFINES EXPT-SETTLEMENT-DATE.
               10  EXPT-YYYY  PIC 9(4).
               10  EXPT-MM    PIC 99.
               10  EXPT-DD    PIC 99.
           05  EXPT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPT-FILLER          PIC X(37).
