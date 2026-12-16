      * ==================================================================
      * COPYBOOK : INCH05L1 - APAC1HULL INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCH05L1.
           05  INCH-REC-TYPE        PIC X(2).
           05  INCH-INCIDENT-NO           PIC X(12).
           05  INCH-HULL-REF              PIC X(10).
           05  INCH-APPROVED-FLAG         PIC X.
           05  INCH-UPDATED-TS            PIC X(26).
           05  INCH-INSURED-NAME          PIC X(60).
           05  INCH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCH-PERIL-CODE            PIC X(4).
           05  INCH-CURRENCY-CODE         PIC X(3).
           05  INCH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INCH-PORT-OF-LOADING       PIC X(5).
           05  INCH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCH-CARGO-CLASS           PIC X(4).
           05  INCH-FILLER          PIC X(29).
