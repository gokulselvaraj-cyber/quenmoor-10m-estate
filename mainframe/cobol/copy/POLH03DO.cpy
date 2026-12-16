      * ==================================================================
      * COPYBOOK : POLH03DO - GULF HULL POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLH03DO.
           05  POLH-REC-TYPE        PIC X(2).
           05  POLH-POLICY-NO             PIC X(12).
           05  POLH-HULL-REF              PIC X(12).
           05  POLH-CANCELLED-FLAG        PIC X.
           05  POLH-TREATY-REF            PIC X(12).
           05  POLH-CURRENCY-CODE         PIC X(3).
           05  POLH-UPDATED-TS            PIC X(26).
           05  POLH-CREATED-BY            PIC X(12).
           05  POLH-SETTLEMENT-DATE       PIC 9(8).
           05  POLH-SETTLEMENT-DATE-R REDEFINES POLH-SETTLEMENT-DATE.
               10  POLH-YYYY  PIC 9(4).
               10  POLH-MM    PIC 99.
               10  POLH-DD    PIC 99.
           05  POLH-PORT-OF-DISCHARGE     PIC X(5).
           05  POLH-PORT-OF-LOADING       PIC X(5).
           05  POLH-CREATED-TS            PIC X(26).
           05  POLH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  POLH-CARGO-CLASS           PIC X(4).
           05  POLH-FILLER          PIC X(28).
