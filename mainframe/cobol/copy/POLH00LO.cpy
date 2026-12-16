      * ==================================================================
      * COPYBOOK : POLH00LO - EMEA HULL POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLH00LO.
           05  POLH-REC-TYPE        PIC X(2).
           05  POLH-POLICY-NO             PIC X(12).
           05  POLH-HULL-REF              PIC X(10).
           05  POLH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  POLH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLH-INSURED-NAME          PIC X(60).
           05  POLH-CREATED-TS            PIC X(26).
           05  POLH-PORT-OF-DISCHARGE     PIC X(5).
           05  POLH-UPDATED-TS            PIC X(26).
           05  POLH-STATUS-CODE           PIC X(3).
           05  POLH-FILLER          PIC X(28).
