      * ==================================================================
      * COPYBOOK : POLT02JO - NORDIC TRANSIT POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLT02JO.
           05  POLT-REC-TYPE        PIC X(2).
           05  POLT-POLICY-NO             PIC X(12).
           05  POLT-TRANSIT-REF           PIC X(12).
           05  POLT-BROKER-REF            PIC X(14).
           05  POLT-CONTACT-EMAIL         PIC X(80).
           05  POLT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  POLT-SURVEYOR-REF          PIC X(12).
           05  POLT-VESSEL-NAME           PIC X(40).
           05  POLT-INSURED-NAME          PIC X(60).
           05  POLT-PORT-OF-LOADING       PIC X(5).
           05  POLT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  POLT-CARGO-CLASS           PIC X(4).
           05  POLT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  POLT-LINE-COUNT            PIC S9(9) COMP.
           05  POLT-FILLER          PIC X(28).
