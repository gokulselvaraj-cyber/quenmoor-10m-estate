      * ==================================================================
      * COPYBOOK : PAYP03XS - BALTIC PROJECT PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYP03XS.
           05  PAYP-REC-TYPE        PIC X(2).
           05  PAYP-PAYMENT-NO            PIC X(12).
           05  PAYP-PROJECT-REF           PIC X(12).
           05  PAYP-VOYAGE-REF            PIC X(16).
           05  PAYP-SETTLEMENT-DATE       PIC 9(8).
           05  PAYP-SETTLEMENT-DATE-R REDEFINES PAYP-SETTLEMENT-DATE.
               10  PAYP-YYYY  PIC 9(4).
               10  PAYP-MM    PIC 99.
               10  PAYP-DD    PIC 99.
           05  PAYP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PAYP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PAYP-REMARKS               PIC X(120).
           05  PAYP-PRIORITY              PIC S9(9) COMP.
           05  PAYP-CONTACT-EMAIL         PIC X(80).
           05  PAYP-CURRENCY-CODE         PIC X(3).
           05  PAYP-PERIL-CODE            PIC X(4).
           05  PAYP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PAYP-EFFECTIVE-DATE        PIC 9(8).
           05  PAYP-EFFECTIVE-DATE-R REDEFINES PAYP-EFFECTIVE-DATE.
               10  PAYP-YYYY  PIC 9(4).
               10  PAYP-MM    PIC 99.
               10  PAYP-DD    PIC 99.
           05  PAYP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYP-FILLER          PIC X(32).
