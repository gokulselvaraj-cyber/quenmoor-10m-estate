      * ==================================================================
      * COPYBOOK : DEPT02PL - NORDIC TRANSIT DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPT02PL.
           05  DEPT-REC-TYPE        PIC X(2).
           05  DEPT-DEPOT-NO              PIC X(12).
           05  DEPT-TRANSIT-REF           PIC X(10).
           05  DEPT-CANCELLED-FLAG        PIC X.
           05  DEPT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPT-CARGO-CLASS           PIC X(4).
           05  DEPT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPT-PRIORITY              PIC S9(9) COMP.
           05  DEPT-QUANTITY              PIC S9(9) COMP.
           05  DEPT-CREATED-BY            PIC X(12).
           05  DEPT-PERIL-CODE            PIC X(4).
           05  DEPT-PORT-OF-DISCHARGE     PIC X(5).
           05  DEPT-FILLER          PIC X(25).
