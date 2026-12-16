      * ==================================================================
      * COPYBOOK : EXPT011X - EMEA TRANSIT EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPT011X.
           05  EXPT-REC-TYPE        PIC X(2).
           05  EXPT-EXPOSURE-NO           PIC X(12).
           05  EXPT-TRANSIT-REF           PIC X(16).
           05  EXPT-LIEN-FLAG             PIC X.
           05  EXPT-CREATED-BY            PIC X(12).
           05  EXPT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXPT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPT-TREATY-REF            PIC X(12).
           05  EXPT-INSURED-NAME          PIC X(60).
           05  EXPT-CREATED-TS            PIC X(26).
           05  EXPT-SETTLEMENT-DATE       PIC 9(8).
           05  EXPT-SETTLEMENT-DATE-R REDEFINES EXPT-SETTLEMENT-DATE.
               10  EXPT-YYYY  PIC 9(4).
               10  EXPT-MM    PIC 99.
               10  EXPT-DD    PIC 99.
           05  EXPT-REMARKS               PIC X(120).
           05  EXPT-PRIORITY              PIC S9(9) COMP.
           05  EXPT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPT-APPROVED-FLAG         PIC X.
           05  EXPT-FILLER          PIC X(37).
