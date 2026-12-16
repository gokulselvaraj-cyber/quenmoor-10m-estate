      * ==================================================================
      * COPYBOOK : ROUP01XC - AMER PROJECT ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUP01XC.
           05  ROUP-REC-TYPE        PIC X(2).
           05  ROUP-ROUTE-NO              PIC X(12).
           05  ROUP-PROJECT-REF           PIC X(10).
           05  ROUP-SURVEYOR-REF          PIC X(12).
           05  ROUP-REMARKS               PIC X(120).
           05  ROUP-CANCELLED-FLAG        PIC X.
           05  ROUP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ROUP-VESSEL-NAME           PIC X(40).
           05  ROUP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ROUP-SETTLEMENT-DATE       PIC 9(8).
           05  ROUP-SETTLEMENT-DATE-R REDEFINES ROUP-SETTLEMENT-DATE.
               10  ROUP-YYYY  PIC 9(4).
               10  ROUP-MM    PIC 99.
               10  ROUP-DD    PIC 99.
           05  ROUP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ROUP-CARGO-CLASS           PIC X(4).
           05  ROUP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ROUP-FILLER          PIC X(16).
