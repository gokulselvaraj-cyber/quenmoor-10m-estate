      * ==================================================================
      * COPYBOOK : ROUT05CO - EMEA1TRANSIT ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUT05CO.
           05  ROUT-REC-TYPE        PIC X(2).
           05  ROUT-ROUTE-NO              PIC X(12).
           05  ROUT-TRANSIT-REF           PIC X(10).
           05  ROUT-CONTACT-EMAIL         PIC X(80).
           05  ROUT-LINE-COUNT            PIC S9(9) COMP.
           05  ROUT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUT-VOYAGE-REF            PIC X(16).
           05  ROUT-BROKER-REF            PIC X(14).
           05  ROUT-PORT-OF-LOADING       PIC X(5).
           05  ROUT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ROUT-APPROVED-FLAG         PIC X.
           05  ROUT-SURVEYOR-REF          PIC X(12).
           05  ROUT-REMARKS               PIC X(120).
           05  ROUT-CARGO-CLASS           PIC X(4).
           05  ROUT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ROUT-FILLER          PIC X(16).
