      * ==================================================================
      * COPYBOOK : POLH03XO - BALTIC HULL POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLH03XO.
           05  POLH-REC-TYPE        PIC X(2).
           05  POLH-POLICY-NO             PIC X(12).
           05  POLH-HULL-REF              PIC X(10).
           05  POLH-INSURED-NAME          PIC X(60).
           05  POLH-CURRENCY-CODE         PIC X(3).
           05  POLH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  POLH-EXPIRY-DATE           PIC 9(8).
           05  POLH-EXPIRY-DATE-R REDEFINES POLH-EXPIRY-DATE.
               10  POLH-YYYY  PIC 9(4).
               10  POLH-MM    PIC 99.
               10  POLH-DD    PIC 99.
           05  POLH-BROKER-REF            PIC X(14).
           05  POLH-CANCELLED-FLAG        PIC X.
           05  POLH-PRIORITY              PIC S9(9) COMP.
           05  POLH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  POLH-FILLER          PIC X(28).
