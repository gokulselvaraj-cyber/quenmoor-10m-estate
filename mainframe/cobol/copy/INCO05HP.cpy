      * ==================================================================
      * COPYBOOK : INCO05HP - EMEA1OFFSHORE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCO05HP.
           05  INCO-REC-TYPE        PIC X(2).
           05  INCO-INCIDENT-NO           PIC X(12).
           05  INCO-OFFSHORE-REF          PIC X(10).
           05  INCO-REMARKS               PIC X(120).
           05  INCO-CURRENCY-CODE         PIC X(3).
           05  INCO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCO-LINE-COUNT            PIC S9(9) COMP.
           05  INCO-CARGO-CLASS           PIC X(4).
           05  INCO-TREATY-REF            PIC X(12).
           05  INCO-QUANTITY              PIC S9(9) COMP.
           05  INCO-FILLER          PIC X(29).
