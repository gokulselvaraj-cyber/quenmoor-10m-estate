      * ==================================================================
      * COPYBOOK : POLT01ZO - AMER TRANSIT POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLT01ZO.
           05  POLT-REC-TYPE        PIC X(2).
           05  POLT-POLICY-NO             PIC X(12).
           05  POLT-TRANSIT-REF           PIC X(16).
           05  POLT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  POLT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  POLT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLT-PRIORITY              PIC S9(9) COMP.
           05  POLT-CARGO-CLASS           PIC X(4).
           05  POLT-PORT-OF-LOADING       PIC X(5).
           05  POLT-PERIL-CODE            PIC X(4).
           05  POLT-TREATY-REF            PIC X(12).
           05  POLT-FILLER          PIC X(28).
