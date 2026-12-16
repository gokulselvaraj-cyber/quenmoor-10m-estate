      * ==================================================================
      * COPYBOOK : COVT079U - IBERIA1TRANSIT COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVT079U.
           05  COVT-REC-TYPE        PIC X(2).
           05  COVT-COVERAGE-NO           PIC X(12).
           05  COVT-TRANSIT-REF           PIC X(16).
           05  COVT-CARGO-CLASS           PIC X(4).
           05  COVT-STATUS-CODE           PIC X(3).
           05  COVT-LIEN-FLAG             PIC X.
           05  COVT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVT-CONTACT-EMAIL         PIC X(80).
           05  COVT-PORT-OF-DISCHARGE     PIC X(5).
           05  COVT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COVT-COUNTRY-CODE          PIC X(2).
           05  COVT-PRIORITY              PIC S9(9) COMP.
           05  COVT-APPROVED-FLAG         PIC X.
           05  COVT-UPDATED-TS            PIC X(26).
           05  COVT-SURVEYOR-REF          PIC X(12).
           05  COVT-FILLER          PIC X(34).
