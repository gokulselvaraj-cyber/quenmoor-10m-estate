      * ==================================================================
      * COPYBOOK : JOUR03MQ - GULF REINSURANCE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUR03MQ.
           05  JOUR-REC-TYPE        PIC X(2).
           05  JOUR-JOURNAL-NO            PIC X(12).
           05  JOUR-REINSURANCE-REF       PIC X(10).
           05  JOUR-CARGO-CLASS           PIC X(4).
           05  JOUR-CANCELLED-FLAG        PIC X.
           05  JOUR-SETTLEMENT-DATE       PIC 9(8).
           05  JOUR-SETTLEMENT-DATE-R REDEFINES JOUR-SETTLEMENT-DATE.
               10  JOUR-YYYY  PIC 9(4).
               10  JOUR-MM    PIC 99.
               10  JOUR-DD    PIC 99.
           05  JOUR-VESSEL-NAME           PIC X(40).
           05  JOUR-REMARKS               PIC X(120).
           05  JOUR-CONTACT-EMAIL         PIC X(80).
           05  JOUR-SURVEYOR-REF          PIC X(12).
           05  JOUR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  JOUR-CURRENCY-CODE         PIC X(3).
           05  JOUR-EXPIRY-DATE           PIC 9(8).
           05  JOUR-EXPIRY-DATE-R REDEFINES JOUR-EXPIRY-DATE.
               10  JOUR-YYYY  PIC 9(4).
               10  JOUR-MM    PIC 99.
               10  JOUR-DD    PIC 99.
           05  JOUR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUR-TREATY-REF            PIC X(12).
           05  JOUR-FILLER          PIC X(18).
