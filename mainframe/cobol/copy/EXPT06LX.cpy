      * ==================================================================
      * COPYBOOK : EXPT06LX - AMER1TRANSIT EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPT06LX.
           05  EXPT-REC-TYPE        PIC X(2).
           05  EXPT-EXPOSURE-NO           PIC X(12).
           05  EXPT-TRANSIT-REF           PIC X(12).
           05  EXPT-CARGO-CLASS           PIC X(4).
           05  EXPT-STATUS-CODE           PIC X(3).
           05  EXPT-CREATED-BY            PIC X(12).
           05  EXPT-LINE-COUNT            PIC S9(9) COMP.
           05  EXPT-PORT-OF-LOADING       PIC X(5).
           05  EXPT-UPDATED-TS            PIC X(26).
           05  EXPT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXPT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPT-CONTACT-EMAIL         PIC X(80).
           05  EXPT-VESSEL-NAME           PIC X(40).
           05  EXPT-PERIL-CODE            PIC X(4).
           05  EXPT-FILLER          PIC X(37).
