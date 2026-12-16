      * ==================================================================
      * COPYBOOK : POLH05LO - APAC1HULL POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLH05LO.
           05  POLH-REC-TYPE        PIC X(2).
           05  POLH-POLICY-NO             PIC X(12).
           05  POLH-HULL-REF              PIC X(12).
           05  POLH-PORT-OF-DISCHARGE     PIC X(5).
           05  POLH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  POLH-VOYAGE-REF            PIC X(16).
           05  POLH-APPROVED-FLAG         PIC X.
           05  POLH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  POLH-SETTLEMENT-DATE       PIC 9(8).
           05  POLH-SETTLEMENT-DATE-R REDEFINES POLH-SETTLEMENT-DATE.
               10  POLH-YYYY  PIC 9(4).
               10  POLH-MM    PIC 99.
               10  POLH-DD    PIC 99.
           05  POLH-FILLER          PIC X(28).
