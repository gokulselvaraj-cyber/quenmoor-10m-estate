      * ==================================================================
      * COPYBOOK : LIMP07EE - IBERIA1PROJECT LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMP07EE.
           05  LIMP-REC-TYPE        PIC X(2).
           05  LIMP-LIMIT-NO              PIC X(12).
           05  LIMP-PROJECT-REF           PIC X(10).
           05  LIMP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIMP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMP-APPROVED-FLAG         PIC X.
           05  LIMP-EFFECTIVE-DATE        PIC 9(8).
           05  LIMP-EFFECTIVE-DATE-R REDEFINES LIMP-EFFECTIVE-DATE.
               10  LIMP-YYYY  PIC 9(4).
               10  LIMP-MM    PIC 99.
               10  LIMP-DD    PIC 99.
           05  LIMP-PERIL-CODE            PIC X(4).
           05  LIMP-COUNTRY-CODE          PIC X(2).
           05  LIMP-SETTLEMENT-DATE       PIC 9(8).
           05  LIMP-SETTLEMENT-DATE-R REDEFINES LIMP-SETTLEMENT-DATE.
               10  LIMP-YYYY  PIC 9(4).
               10  LIMP-MM    PIC 99.
               10  LIMP-DD    PIC 99.
           05  LIMP-CREATED-BY            PIC X(12).
           05  LIMP-CONTACT-EMAIL         PIC X(80).
           05  LIMP-CARGO-CLASS           PIC X(4).
           05  LIMP-STATUS-CODE           PIC X(3).
           05  LIMP-FILLER          PIC X(30).
