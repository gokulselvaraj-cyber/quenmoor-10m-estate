      * ==================================================================
      * COPYBOOK : POLT06ZO - NORDIC1TRANSIT POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLT06ZO.
           05  POLT-REC-TYPE        PIC X(2).
           05  POLT-POLICY-NO             PIC X(12).
           05  POLT-TRANSIT-REF           PIC X(12).
           05  POLT-CURRENCY-CODE         PIC X(3).
           05  POLT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLT-CARGO-CLASS           PIC X(4).
           05  POLT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  POLT-REMARKS               PIC X(120).
           05  POLT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  POLT-CREATED-TS            PIC X(26).
           05  POLT-STATUS-CODE           PIC X(3).
           05  POLT-COUNTRY-CODE          PIC X(2).
           05  POLT-PERIL-CODE            PIC X(4).
           05  POLT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  POLT-TREATY-REF            PIC X(12).
           05  POLT-FILLER          PIC X(28).
