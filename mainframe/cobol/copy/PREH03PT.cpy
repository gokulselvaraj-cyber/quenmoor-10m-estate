      * ==================================================================
      * COPYBOOK : PREH03PT - GULF HULL PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREH03PT.
           05  PREH-REC-TYPE        PIC X(2).
           05  PREH-PREMIUM-NO            PIC X(12).
           05  PREH-HULL-REF              PIC X(12).
           05  PREH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PREH-PORT-OF-DISCHARGE     PIC X(5).
           05  PREH-SURVEYOR-REF          PIC X(12).
           05  PREH-PERIL-CODE            PIC X(4).
           05  PREH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PREH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PREH-QUANTITY              PIC S9(9) COMP.
           05  PREH-BROKER-REF            PIC X(14).
           05  PREH-PRIORITY              PIC S9(9) COMP.
           05  PREH-CONTACT-EMAIL         PIC X(80).
           05  PREH-CREATED-BY            PIC X(12).
           05  PREH-CARGO-CLASS           PIC X(4).
           05  PREH-FILLER          PIC X(33).
