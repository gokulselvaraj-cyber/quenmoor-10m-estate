      * ==================================================================
      * COPYBOOK : PERT06OV - NORDIC1TRANSIT PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERT06OV.
           05  PERT-REC-TYPE        PIC X(2).
           05  PERT-PERIL-NO              PIC X(12).
           05  PERT-TRANSIT-REF           PIC X(10).
           05  PERT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PERT-PRIORITY              PIC S9(9) COMP.
           05  PERT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERT-INSURED-NAME          PIC X(60).
           05  PERT-CARGO-CLASS           PIC X(4).
           05  PERT-CURRENCY-CODE         PIC X(3).
           05  PERT-PORT-OF-DISCHARGE     PIC X(5).
           05  PERT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PERT-FILLER          PIC X(23).
