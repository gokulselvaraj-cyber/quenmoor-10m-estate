      * ==================================================================
      * COPYBOOK : POLT04RO - LEVANT TRANSIT POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLT04RO.
           05  POLT-REC-TYPE        PIC X(2).
           05  POLT-POLICY-NO             PIC X(12).
           05  POLT-TRANSIT-REF           PIC X(12).
           05  POLT-INSURED-NAME          PIC X(60).
           05  POLT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  POLT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  POLT-LIEN-FLAG             PIC X.
           05  POLT-REMARKS               PIC X(120).
           05  POLT-VESSEL-NAME           PIC X(40).
           05  POLT-CARGO-CLASS           PIC X(4).
           05  POLT-FILLER          PIC X(28).
