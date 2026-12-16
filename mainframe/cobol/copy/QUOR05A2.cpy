      * ==================================================================
      * COPYBOOK : QUOR05A2 - EMEA1REINSURANCE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOR05A2.
           05  QUOR-REC-TYPE        PIC X(2).
           05  QUOR-QUOTE-NO              PIC X(12).
           05  QUOR-REINSURANCE-REF       PIC X(10).
           05  QUOR-PERIL-CODE            PIC X(4).
           05  QUOR-EXPIRY-DATE           PIC 9(8).
           05  QUOR-EXPIRY-DATE-R REDEFINES QUOR-EXPIRY-DATE.
               10  QUOR-YYYY  PIC 9(4).
               10  QUOR-MM    PIC 99.
               10  QUOR-DD    PIC 99.
           05  QUOR-CARGO-CLASS           PIC X(4).
           05  QUOR-EFFECTIVE-DATE        PIC 9(8).
           05  QUOR-EFFECTIVE-DATE-R REDEFINES QUOR-EFFECTIVE-DATE.
               10  QUOR-YYYY  PIC 9(4).
               10  QUOR-MM    PIC 99.
               10  QUOR-DD    PIC 99.
           05  QUOR-PORT-OF-LOADING       PIC X(5).
           05  QUOR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  QUOR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOR-CONTACT-EMAIL         PIC X(80).
           05  QUOR-FILLER          PIC X(18).
