      * ==================================================================
      * COPYBOOK : MANR06JB - AMER1REINSURANCE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANR06JB.
           05  MANR-REC-TYPE        PIC X(2).
           05  MANR-MANIFEST-NO           PIC X(12).
           05  MANR-REINSURANCE-REF       PIC X(10).
           05  MANR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  MANR-APPROVED-FLAG         PIC X.
           05  MANR-EFFECTIVE-DATE        PIC 9(8).
           05  MANR-EFFECTIVE-DATE-R REDEFINES MANR-EFFECTIVE-DATE.
               10  MANR-YYYY  PIC 9(4).
               10  MANR-MM    PIC 99.
               10  MANR-DD    PIC 99.
           05  MANR-PORT-OF-DISCHARGE     PIC X(5).
           05  MANR-QUANTITY              PIC S9(9) COMP.
           05  MANR-CREATED-TS            PIC X(26).
           05  MANR-CARGO-CLASS           PIC X(4).
           05  MANR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANR-CONTACT-EMAIL         PIC X(80).
           05  MANR-FILLER          PIC X(39).
