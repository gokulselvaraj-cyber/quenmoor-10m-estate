      * ==================================================================
      * COPYBOOK : CLAO06X6 - NORDIC1OFFSHORE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAO06X6.
           05  CLAO-REC-TYPE        PIC X(2).
           05  CLAO-CLAUSE-NO             PIC X(12).
           05  CLAO-OFFSHORE-REF          PIC X(12).
           05  CLAO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAO-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAO-CARGO-CLASS           PIC X(4).
           05  CLAO-VESSEL-NAME           PIC X(40).
           05  CLAO-COUNTRY-CODE          PIC X(2).
           05  CLAO-CONTACT-EMAIL         PIC X(80).
           05  CLAO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAO-FILLER          PIC X(34).
