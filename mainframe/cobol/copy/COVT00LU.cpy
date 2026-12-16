      * ==================================================================
      * COPYBOOK : COVT00LU - EMEA TRANSIT COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVT00LU.
           05  COVT-REC-TYPE        PIC X(2).
           05  COVT-COVERAGE-NO           PIC X(12).
           05  COVT-TRANSIT-REF           PIC X(16).
           05  COVT-EXPIRY-DATE           PIC 9(8).
           05  COVT-EXPIRY-DATE-R REDEFINES COVT-EXPIRY-DATE.
               10  COVT-YYYY  PIC 9(4).
               10  COVT-MM    PIC 99.
               10  COVT-DD    PIC 99.
           05  COVT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVT-TREATY-REF            PIC X(12).
           05  COVT-CREATED-TS            PIC X(26).
           05  COVT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COVT-SETTLEMENT-DATE       PIC 9(8).
           05  COVT-SETTLEMENT-DATE-R REDEFINES COVT-SETTLEMENT-DATE.
               10  COVT-YYYY  PIC 9(4).
               10  COVT-MM    PIC 99.
               10  COVT-DD    PIC 99.
           05  COVT-VOYAGE-REF            PIC X(16).
           05  COVT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COVT-CONTACT-EMAIL         PIC X(80).
           05  COVT-CREATED-BY            PIC X(12).
           05  COVT-FILLER          PIC X(34).
