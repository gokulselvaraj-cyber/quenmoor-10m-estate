      * ==================================================================
      * COPYBOOK : MANC03XZ - BALTIC CARGO MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANC03XZ.
           05  MANC-REC-TYPE        PIC X(2).
           05  MANC-MANIFEST-NO           PIC X(12).
           05  MANC-CARGO-REF             PIC X(10).
           05  MANC-COUNTRY-CODE          PIC X(2).
           05  MANC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  MANC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  MANC-VESSEL-NAME           PIC X(40).
           05  MANC-TREATY-REF            PIC X(12).
           05  MANC-CARGO-CLASS           PIC X(4).
           05  MANC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  MANC-EXPIRY-DATE           PIC 9(8).
           05  MANC-EXPIRY-DATE-R REDEFINES MANC-EXPIRY-DATE.
               10  MANC-YYYY  PIC 9(4).
               10  MANC-MM    PIC 99.
               10  MANC-DD    PIC 99.
           05  MANC-FILLER          PIC X(39).
