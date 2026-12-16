      * ==================================================================
      * COPYBOOK : POLT01FO - APAC TRANSIT POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLT01FO.
           05  POLT-REC-TYPE        PIC X(2).
           05  POLT-POLICY-NO             PIC X(12).
           05  POLT-TRANSIT-REF           PIC X(16).
           05  POLT-INSURED-NAME          PIC X(60).
           05  POLT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  POLT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  POLT-CANCELLED-FLAG        PIC X.
           05  POLT-LIEN-FLAG             PIC X.
           05  POLT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  POLT-CREATED-TS            PIC X(26).
           05  POLT-CURRENCY-CODE         PIC X(3).
           05  POLT-FILLER          PIC X(28).
