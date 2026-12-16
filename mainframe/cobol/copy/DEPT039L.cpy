      * ==================================================================
      * COPYBOOK : DEPT039L - IBERIA TRANSIT DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPT039L.
           05  DEPT-REC-TYPE        PIC X(2).
           05  DEPT-DEPOT-NO              PIC X(12).
           05  DEPT-TRANSIT-REF           PIC X(12).
           05  DEPT-REMARKS               PIC X(120).
           05  DEPT-BROKER-REF            PIC X(14).
           05  DEPT-UPDATED-TS            PIC X(26).
           05  DEPT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEPT-TREATY-REF            PIC X(12).
           05  DEPT-VOYAGE-REF            PIC X(16).
           05  DEPT-CURRENCY-CODE         PIC X(3).
           05  DEPT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEPT-FILLER          PIC X(25).
