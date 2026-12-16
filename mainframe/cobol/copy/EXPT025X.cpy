      * ==================================================================
      * COPYBOOK : EXPT025X - AMER TRANSIT EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPT025X.
           05  EXPT-REC-TYPE        PIC X(2).
           05  EXPT-EXPOSURE-NO           PIC X(12).
           05  EXPT-TRANSIT-REF           PIC X(12).
           05  EXPT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPT-QUANTITY              PIC S9(9) COMP.
           05  EXPT-PRIORITY              PIC S9(9) COMP.
           05  EXPT-SURVEYOR-REF          PIC X(12).
           05  EXPT-VESSEL-NAME           PIC X(40).
           05  EXPT-COUNTRY-CODE          PIC X(2).
           05  EXPT-LINE-COUNT            PIC S9(9) COMP.
           05  EXPT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPT-FILLER          PIC X(37).
