      * ==================================================================
      * COPYBOOK : JOUR05UQ - APAC1REINSURANCE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUR05UQ.
           05  JOUR-REC-TYPE        PIC X(2).
           05  JOUR-JOURNAL-NO            PIC X(12).
           05  JOUR-REINSURANCE-REF       PIC X(16).
           05  JOUR-INSURED-NAME          PIC X(60).
           05  JOUR-EXPIRY-DATE           PIC 9(8).
           05  JOUR-EXPIRY-DATE-R REDEFINES JOUR-EXPIRY-DATE.
               10  JOUR-YYYY  PIC 9(4).
               10  JOUR-MM    PIC 99.
               10  JOUR-DD    PIC 99.
           05  JOUR-VESSEL-NAME           PIC X(40).
           05  JOUR-REMARKS               PIC X(120).
           05  JOUR-CANCELLED-FLAG        PIC X.
           05  JOUR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUR-PORT-OF-DISCHARGE     PIC X(5).
           05  JOUR-CARGO-CLASS           PIC X(4).
           05  JOUR-PORT-OF-LOADING       PIC X(5).
           05  JOUR-CURRENCY-CODE         PIC X(3).
           05  JOUR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  JOUR-CONTACT-EMAIL         PIC X(80).
           05  JOUR-FILLER          PIC X(18).
