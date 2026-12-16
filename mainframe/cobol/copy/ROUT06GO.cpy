      * ==================================================================
      * COPYBOOK : ROUT06GO - AMER1TRANSIT ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUT06GO.
           05  ROUT-REC-TYPE        PIC X(2).
           05  ROUT-ROUTE-NO              PIC X(12).
           05  ROUT-TRANSIT-REF           PIC X(16).
           05  ROUT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ROUT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUT-PORT-OF-DISCHARGE     PIC X(5).
           05  ROUT-SURVEYOR-REF          PIC X(12).
           05  ROUT-COUNTRY-CODE          PIC X(2).
           05  ROUT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ROUT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ROUT-LINE-COUNT            PIC S9(9) COMP.
           05  ROUT-CARGO-CLASS           PIC X(4).
           05  ROUT-LIEN-FLAG             PIC X.
           05  ROUT-INSURED-NAME          PIC X(60).
           05  ROUT-CONTACT-EMAIL         PIC X(80).
           05  ROUT-FILLER          PIC X(16).
