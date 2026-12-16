      * ==================================================================
      * COPYBOOK : ROUP07HC - IBERIA1PROJECT ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUP07HC.
           05  ROUP-REC-TYPE        PIC X(2).
           05  ROUP-ROUTE-NO              PIC X(12).
           05  ROUP-PROJECT-REF           PIC X(16).
           05  ROUP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ROUP-LINE-COUNT            PIC S9(9) COMP.
           05  ROUP-REMARKS               PIC X(120).
           05  ROUP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ROUP-APPROVED-FLAG         PIC X.
           05  ROUP-PRIORITY              PIC S9(9) COMP.
           05  ROUP-TREATY-REF            PIC X(12).
           05  ROUP-BROKER-REF            PIC X(14).
           05  ROUP-CARGO-CLASS           PIC X(4).
           05  ROUP-FILLER          PIC X(16).
