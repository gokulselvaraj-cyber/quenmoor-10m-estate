      * ==================================================================
      * COPYBOOK : TARS05J5 - EMEA1STORAGE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARS05J5.
           05  TARS-REC-TYPE        PIC X(2).
           05  TARS-TARIFF-NO             PIC X(12).
           05  TARS-STORAGE-REF           PIC X(16).
           05  TARS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TARS-CONTACT-EMAIL         PIC X(80).
           05  TARS-EXPIRY-DATE           PIC 9(8).
           05  TARS-EXPIRY-DATE-R REDEFINES TARS-EXPIRY-DATE.
               10  TARS-YYYY  PIC 9(4).
               10  TARS-MM    PIC 99.
               10  TARS-DD    PIC 99.
           05  TARS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TARS-CARGO-CLASS           PIC X(4).
           05  TARS-VESSEL-NAME           PIC X(40).
           05  TARS-VOYAGE-REF            PIC X(16).
           05  TARS-FILLER          PIC X(33).
