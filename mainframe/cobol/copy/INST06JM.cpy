      * ==================================================================
      * COPYBOOK : INST06JM - AMER1TRANSIT INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INST06JM.
           05  INST-REC-TYPE        PIC X(2).
           05  INST-INSPECTION-NO         PIC X(12).
           05  INST-TRANSIT-REF           PIC X(12).
           05  INST-BROKER-REF            PIC X(14).
           05  INST-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INST-CANCELLED-FLAG        PIC X.
           05  INST-CARGO-CLASS           PIC X(4).
           05  INST-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INST-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INST-STATUS-CODE           PIC X(3).
           05  INST-REMARKS               PIC X(120).
           05  INST-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INST-FILLER          PIC X(26).
