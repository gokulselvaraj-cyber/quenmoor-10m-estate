      * ==================================================================
      * COPYBOOK : INCO011P - EMEA OFFSHORE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCO011P.
           05  INCO-REC-TYPE        PIC X(2).
           05  INCO-INCIDENT-NO           PIC X(12).
           05  INCO-OFFSHORE-REF          PIC X(12).
           05  INCO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INCO-INSURED-NAME          PIC X(60).
           05  INCO-PORT-OF-DISCHARGE     PIC X(5).
           05  INCO-TREATY-REF            PIC X(12).
           05  INCO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCO-BROKER-REF            PIC X(14).
           05  INCO-CARGO-CLASS           PIC X(4).
           05  INCO-CURRENCY-CODE         PIC X(3).
           05  INCO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INCO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCO-FILLER          PIC X(29).
