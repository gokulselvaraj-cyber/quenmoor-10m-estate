      * ==================================================================
      * COPYBOOK : PREO05UH - APAC1OFFSHORE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREO05UH.
           05  PREO-REC-TYPE        PIC X(2).
           05  PREO-PREMIUM-NO            PIC X(12).
           05  PREO-OFFSHORE-REF          PIC X(16).
           05  PREO-CONTACT-EMAIL         PIC X(80).
           05  PREO-CARGO-CLASS           PIC X(4).
           05  PREO-QUANTITY              PIC S9(9) COMP.
           05  PREO-PRIORITY              PIC S9(9) COMP.
           05  PREO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PREO-INSURED-NAME          PIC X(60).
           05  PREO-PERIL-CODE            PIC X(4).
           05  PREO-CURRENCY-CODE         PIC X(3).
           05  PREO-EFFECTIVE-DATE        PIC 9(8).
           05  PREO-EFFECTIVE-DATE-R REDEFINES PREO-EFFECTIVE-DATE.
               10  PREO-YYYY  PIC 9(4).
               10  PREO-MM    PIC 99.
               10  PREO-DD    PIC 99.
           05  PREO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREO-UPDATED-TS            PIC X(26).
           05  PREO-CREATED-BY            PIC X(12).
           05  PREO-FILLER          PIC X(33).
