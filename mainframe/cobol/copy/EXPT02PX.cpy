      * ==================================================================
      * COPYBOOK : EXPT02PX - NORDIC TRANSIT EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPT02PX.
           05  EXPT-REC-TYPE        PIC X(2).
           05  EXPT-EXPOSURE-NO           PIC X(12).
           05  EXPT-TRANSIT-REF           PIC X(10).
           05  EXPT-REMARKS               PIC X(120).
           05  EXPT-SETTLEMENT-DATE       PIC 9(8).
           05  EXPT-SETTLEMENT-DATE-R REDEFINES EXPT-SETTLEMENT-DATE.
               10  EXPT-YYYY  PIC 9(4).
               10  EXPT-MM    PIC 99.
               10  EXPT-DD    PIC 99.
           05  EXPT-PERIL-CODE            PIC X(4).
           05  EXPT-QUANTITY              PIC S9(9) COMP.
           05  EXPT-SURVEYOR-REF          PIC X(12).
           05  EXPT-CREATED-BY            PIC X(12).
           05  EXPT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPT-PORT-OF-DISCHARGE     PIC X(5).
           05  EXPT-FILLER          PIC X(37).
