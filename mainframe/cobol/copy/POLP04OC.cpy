      * ==================================================================
      * COPYBOOK : POLP04OC - LEVANT PROJECT POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLP04OC.
           05  POLP-REC-TYPE        PIC X(2).
           05  POLP-POLICY-NO             PIC X(12).
           05  POLP-PROJECT-REF           PIC X(10).
           05  POLP-CONTACT-EMAIL         PIC X(80).
           05  POLP-CURRENCY-CODE         PIC X(3).
           05  POLP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  POLP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  POLP-PORT-OF-DISCHARGE     PIC X(5).
           05  POLP-REMARKS               PIC X(120).
           05  POLP-BROKER-REF            PIC X(14).
           05  POLP-FILLER          PIC X(28).
