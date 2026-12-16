      * ==================================================================
      * COPYBOOK : PAYP03DS - GULF PROJECT PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYP03DS.
           05  PAYP-REC-TYPE        PIC X(2).
           05  PAYP-PAYMENT-NO            PIC X(12).
           05  PAYP-PROJECT-REF           PIC X(10).
           05  PAYP-EXPIRY-DATE           PIC 9(8).
           05  PAYP-EXPIRY-DATE-R REDEFINES PAYP-EXPIRY-DATE.
               10  PAYP-YYYY  PIC 9(4).
               10  PAYP-MM    PIC 99.
               10  PAYP-DD    PIC 99.
           05  PAYP-CREATED-BY            PIC X(12).
           05  PAYP-TREATY-REF            PIC X(12).
           05  PAYP-CONTACT-EMAIL         PIC X(80).
           05  PAYP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PAYP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PAYP-REMARKS               PIC X(120).
           05  PAYP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYP-EFFECTIVE-DATE        PIC 9(8).
           05  PAYP-EFFECTIVE-DATE-R REDEFINES PAYP-EFFECTIVE-DATE.
               10  PAYP-YYYY  PIC 9(4).
               10  PAYP-MM    PIC 99.
               10  PAYP-DD    PIC 99.
           05  PAYP-FILLER          PIC X(32).
