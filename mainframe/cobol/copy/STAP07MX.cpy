      * ==================================================================
      * COPYBOOK : STAP07MX - IBERIA1PROJECT STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAP07MX.
           05  STAP-REC-TYPE        PIC X(2).
           05  STAP-STATEMENT-NO          PIC X(12).
           05  STAP-PROJECT-REF           PIC X(12).
           05  STAP-CREATED-TS            PIC X(26).
           05  STAP-VESSEL-NAME           PIC X(40).
           05  STAP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  STAP-LIEN-FLAG             PIC X.
           05  STAP-CARGO-CLASS           PIC X(4).
           05  STAP-APPROVED-FLAG         PIC X.
           05  STAP-QUANTITY              PIC S9(9) COMP.
           05  STAP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  STAP-PORT-OF-LOADING       PIC X(5).
           05  STAP-FILLER          PIC X(25).
