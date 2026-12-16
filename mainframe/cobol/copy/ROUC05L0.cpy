      * ==================================================================
      * COPYBOOK : ROUC05L0 - APAC1CARGO ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUC05L0.
           05  ROUC-REC-TYPE        PIC X(2).
           05  ROUC-ROUTE-NO              PIC X(12).
           05  ROUC-CARGO-REF             PIC X(10).
           05  ROUC-BROKER-REF            PIC X(14).
           05  ROUC-PRIORITY              PIC S9(9) COMP.
           05  ROUC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ROUC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ROUC-VESSEL-NAME           PIC X(40).
           05  ROUC-PORT-OF-LOADING       PIC X(5).
           05  ROUC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ROUC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ROUC-CARGO-CLASS           PIC X(4).
           05  ROUC-CANCELLED-FLAG        PIC X.
           05  ROUC-COUNTRY-CODE          PIC X(2).
           05  ROUC-FILLER          PIC X(28).
