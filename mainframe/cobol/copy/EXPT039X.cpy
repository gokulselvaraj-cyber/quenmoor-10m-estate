      * ==================================================================
      * COPYBOOK : EXPT039X - IBERIA TRANSIT EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPT039X.
           05  EXPT-REC-TYPE        PIC X(2).
           05  EXPT-EXPOSURE-NO           PIC X(12).
           05  EXPT-TRANSIT-REF           PIC X(16).
           05  EXPT-CREATED-TS            PIC X(26).
           05  EXPT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXPT-CANCELLED-FLAG        PIC X.
           05  EXPT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPT-VOYAGE-REF            PIC X(16).
           05  EXPT-SETTLEMENT-DATE       PIC 9(8).
           05  EXPT-SETTLEMENT-DATE-R REDEFINES EXPT-SETTLEMENT-DATE.
               10  EXPT-YYYY  PIC 9(4).
               10  EXPT-MM    PIC 99.
               10  EXPT-DD    PIC 99.
           05  EXPT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPT-APPROVED-FLAG         PIC X.
           05  EXPT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXPT-FILLER          PIC X(37).
