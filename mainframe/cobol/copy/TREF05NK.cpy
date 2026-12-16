      * ==================================================================
      * COPYBOOK : TREF05NK - APAC1FLEET TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREF05NK.
           05  TREF-REC-TYPE        PIC X(2).
           05  TREF-TREATY-NO             PIC X(12).
           05  TREF-FLEET-REF             PIC X(12).
           05  TREF-BROKER-REF            PIC X(14).
           05  TREF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TREF-CARGO-CLASS           PIC X(4).
           05  TREF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TREF-CANCELLED-FLAG        PIC X.
           05  TREF-APPROVED-FLAG         PIC X.
           05  TREF-INSURED-NAME          PIC X(60).
           05  TREF-EXPIRY-DATE           PIC 9(8).
           05  TREF-EXPIRY-DATE-R REDEFINES TREF-EXPIRY-DATE.
               10  TREF-YYYY  PIC 9(4).
               10  TREF-MM    PIC 99.
               10  TREF-DD    PIC 99.
           05  TREF-PORT-OF-LOADING       PIC X(5).
           05  TREF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREF-CREATED-BY            PIC X(12).
           05  TREF-PERIL-CODE            PIC X(4).
           05  TREF-FILLER          PIC X(24).
