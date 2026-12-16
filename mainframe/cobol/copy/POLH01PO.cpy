      * ==================================================================
      * COPYBOOK : POLH01PO - AMER HULL POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLH01PO.
           05  POLH-REC-TYPE        PIC X(2).
           05  POLH-POLICY-NO             PIC X(12).
           05  POLH-HULL-REF              PIC X(12).
           05  POLH-PRIORITY              PIC S9(9) COMP.
           05  POLH-CREATED-BY            PIC X(12).
           05  POLH-CARGO-CLASS           PIC X(4).
           05  POLH-PORT-OF-LOADING       PIC X(5).
           05  POLH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLH-STATUS-CODE           PIC X(3).
           05  POLH-CANCELLED-FLAG        PIC X.
           05  POLH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  POLH-PERIL-CODE            PIC X(4).
           05  POLH-UPDATED-TS            PIC X(26).
           05  POLH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  POLH-BROKER-REF            PIC X(14).
           05  POLH-FILLER          PIC X(28).
