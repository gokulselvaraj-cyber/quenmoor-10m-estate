      * ==================================================================
      * COPYBOOK : ROUT020O - AMER TRANSIT ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUT020O.
           05  ROUT-REC-TYPE        PIC X(2).
           05  ROUT-ROUTE-NO              PIC X(12).
           05  ROUT-TRANSIT-REF           PIC X(16).
           05  ROUT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ROUT-STATUS-CODE           PIC X(3).
           05  ROUT-LINE-COUNT            PIC S9(9) COMP.
           05  ROUT-CARGO-CLASS           PIC X(4).
           05  ROUT-QUANTITY              PIC S9(9) COMP.
           05  ROUT-UPDATED-TS            PIC X(26).
           05  ROUT-CANCELLED-FLAG        PIC X.
           05  ROUT-VESSEL-NAME           PIC X(40).
           05  ROUT-LIEN-FLAG             PIC X.
           05  ROUT-FILLER          PIC X(16).
