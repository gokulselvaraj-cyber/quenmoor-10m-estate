      * ==================================================================
      * COPYBOOK : CANS03TU - GULF STORAGE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANS03TU.
           05  CANS-REC-TYPE        PIC X(2).
           05  CANS-CANCELLATION-NO       PIC X(12).
           05  CANS-STORAGE-REF           PIC X(12).
           05  CANS-TREATY-REF            PIC X(12).
           05  CANS-CURRENCY-CODE         PIC X(3).
           05  CANS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANS-REMARKS               PIC X(120).
           05  CANS-PRIORITY              PIC S9(9) COMP.
           05  CANS-LIEN-FLAG             PIC X.
           05  CANS-BROKER-REF            PIC X(14).
           05  CANS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANS-CARGO-CLASS           PIC X(4).
           05  CANS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CANS-FILLER          PIC X(34).
