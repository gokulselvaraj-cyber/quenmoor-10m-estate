      * ==================================================================
      * COPYBOOK : CERP06EN - AMER1PROJECT CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERP06EN.
           05  CERP-REC-TYPE        PIC X(2).
           05  CERP-CERTIFICATE-NO        PIC X(12).
           05  CERP-PROJECT-REF           PIC X(10).
           05  CERP-EFFECTIVE-DATE        PIC 9(8).
           05  CERP-EFFECTIVE-DATE-R REDEFINES CERP-EFFECTIVE-DATE.
               10  CERP-YYYY  PIC 9(4).
               10  CERP-MM    PIC 99.
               10  CERP-DD    PIC 99.
           05  CERP-INSURED-NAME          PIC X(60).
           05  CERP-REMARKS               PIC X(120).
           05  CERP-CARGO-CLASS           PIC X(4).
           05  CERP-EXPIRY-DATE           PIC 9(8).
           05  CERP-EXPIRY-DATE-R REDEFINES CERP-EXPIRY-DATE.
               10  CERP-YYYY  PIC 9(4).
               10  CERP-MM    PIC 99.
               10  CERP-DD    PIC 99.
           05  CERP-STATUS-CODE           PIC X(3).
           05  CERP-QUANTITY              PIC S9(9) COMP.
           05  CERP-CONTACT-EMAIL         PIC X(80).
           05  CERP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CERP-CURRENCY-CODE         PIC X(3).
           05  CERP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CERP-FILLER          PIC X(39).
