      * ==================================================================
      * COPYBOOK : EXPT05HX - EMEA1TRANSIT EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPT05HX.
           05  EXPT-REC-TYPE        PIC X(2).
           05  EXPT-EXPOSURE-NO           PIC X(12).
           05  EXPT-TRANSIT-REF           PIC X(10).
           05  EXPT-APPROVED-FLAG         PIC X.
           05  EXPT-PERIL-CODE            PIC X(4).
           05  EXPT-SURVEYOR-REF          PIC X(12).
           05  EXPT-PRIORITY              PIC S9(9) COMP.
           05  EXPT-PORT-OF-DISCHARGE     PIC X(5).
           05  EXPT-EXPIRY-DATE           PIC 9(8).
           05  EXPT-EXPIRY-DATE-R REDEFINES EXPT-EXPIRY-DATE.
               10  EXPT-YYYY  PIC 9(4).
               10  EXPT-MM    PIC 99.
               10  EXPT-DD    PIC 99.
           05  EXPT-TREATY-REF            PIC X(12).
           05  EXPT-CREATED-BY            PIC X(12).
           05  EXPT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXPT-LINE-COUNT            PIC S9(9) COMP.
           05  EXPT-CARGO-CLASS           PIC X(4).
           05  EXPT-FILLER          PIC X(37).
