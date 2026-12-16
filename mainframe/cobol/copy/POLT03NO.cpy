      * ==================================================================
      * COPYBOOK : POLT03NO - GULF TRANSIT POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLT03NO.
           05  POLT-REC-TYPE        PIC X(2).
           05  POLT-POLICY-NO             PIC X(12).
           05  POLT-TRANSIT-REF           PIC X(12).
           05  POLT-REMARKS               PIC X(120).
           05  POLT-CARGO-CLASS           PIC X(4).
           05  POLT-CREATED-TS            PIC X(26).
           05  POLT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  POLT-PORT-OF-DISCHARGE     PIC X(5).
           05  POLT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLT-CONTACT-EMAIL         PIC X(80).
           05  POLT-FILLER          PIC X(28).
