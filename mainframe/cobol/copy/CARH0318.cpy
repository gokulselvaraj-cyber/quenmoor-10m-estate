      * ==================================================================
      * COPYBOOK : CARH0318 - IBERIA HULL CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARH0318.
           05  CARH-REC-TYPE        PIC X(2).
           05  CARH-CARRIER-NO            PIC X(12).
           05  CARH-HULL-REF              PIC X(12).
           05  CARH-PERIL-CODE            PIC X(4).
           05  CARH-STATUS-CODE           PIC X(3).
           05  CARH-CURRENCY-CODE         PIC X(3).
           05  CARH-CREATED-BY            PIC X(12).
           05  CARH-VESSEL-NAME           PIC X(40).
           05  CARH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CARH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CARH-CARGO-CLASS           PIC X(4).
           05  CARH-VOYAGE-REF            PIC X(16).
           05  CARH-CREATED-TS            PIC X(26).
           05  CARH-FILLER          PIC X(36).
