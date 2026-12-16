      * ==================================================================
      * COPYBOOK : COVT02TU - IBERIA TRANSIT COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVT02TU.
           05  COVT-REC-TYPE        PIC X(2).
           05  COVT-COVERAGE-NO           PIC X(12).
           05  COVT-TRANSIT-REF           PIC X(16).
           05  COVT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVT-VESSEL-NAME           PIC X(40).
           05  COVT-PERIL-CODE            PIC X(4).
           05  COVT-BROKER-REF            PIC X(14).
           05  COVT-CREATED-BY            PIC X(12).
           05  COVT-CARGO-CLASS           PIC X(4).
           05  COVT-LINE-COUNT            PIC S9(9) COMP.
           05  COVT-PORT-OF-LOADING       PIC X(5).
           05  COVT-LIEN-FLAG             PIC X.
           05  COVT-FILLER          PIC X(34).
