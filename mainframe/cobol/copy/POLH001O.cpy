      * ==================================================================
      * COPYBOOK : POLH001O - HULL POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLH001O.
           05  POLH-REC-TYPE        PIC X(2).
           05  POLH-POLICY-NO             PIC X(12).
           05  POLH-HULL-REF              PIC X(12).
           05  POLH-VOYAGE-REF            PIC X(16).
           05  POLH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  POLH-UPDATED-TS            PIC X(26).
           05  POLH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  POLH-APPROVED-FLAG         PIC X.
           05  POLH-LIEN-FLAG             PIC X.
           05  POLH-PORT-OF-LOADING       PIC X(5).
           05  POLH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  POLH-LINE-COUNT            PIC S9(9) COMP.
           05  POLH-BROKER-REF            PIC X(14).
           05  POLH-FILLER          PIC X(28).
