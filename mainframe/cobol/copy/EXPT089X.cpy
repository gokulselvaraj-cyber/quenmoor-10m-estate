      * ==================================================================
      * COPYBOOK : EXPT089X - GULF1TRANSIT EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPT089X.
           05  EXPT-REC-TYPE        PIC X(2).
           05  EXPT-EXPOSURE-NO           PIC X(12).
           05  EXPT-TRANSIT-REF           PIC X(12).
           05  EXPT-CANCELLED-FLAG        PIC X.
           05  EXPT-LIEN-FLAG             PIC X.
           05  EXPT-APPROVED-FLAG         PIC X.
           05  EXPT-INSURED-NAME          PIC X(60).
           05  EXPT-QUANTITY              PIC S9(9) COMP.
           05  EXPT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXPT-STATUS-CODE           PIC X(3).
           05  EXPT-COUNTRY-CODE          PIC X(2).
           05  EXPT-CARGO-CLASS           PIC X(4).
           05  EXPT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXPT-FILLER          PIC X(37).
