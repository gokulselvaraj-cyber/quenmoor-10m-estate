      * ==================================================================
      * COPYBOOK : CARH06X8 - NORDIC1HULL CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARH06X8.
           05  CARH-REC-TYPE        PIC X(2).
           05  CARH-CARRIER-NO            PIC X(12).
           05  CARH-HULL-REF              PIC X(10).
           05  CARH-CANCELLED-FLAG        PIC X.
           05  CARH-CONTACT-EMAIL         PIC X(80).
           05  CARH-SURVEYOR-REF          PIC X(12).
           05  CARH-UPDATED-TS            PIC X(26).
           05  CARH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CARH-APPROVED-FLAG         PIC X.
           05  CARH-PERIL-CODE            PIC X(4).
           05  CARH-CARGO-CLASS           PIC X(4).
           05  CARH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CARH-PORT-OF-DISCHARGE     PIC X(5).
           05  CARH-FILLER          PIC X(36).
