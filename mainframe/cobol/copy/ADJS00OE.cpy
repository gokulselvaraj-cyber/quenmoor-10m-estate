      * ==================================================================
      * COPYBOOK : ADJS00OE - EMEA STORAGE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJS00OE.
           05  ADJS-REC-TYPE        PIC X(2).
           05  ADJS-ADJUSTER-NO           PIC X(12).
           05  ADJS-STORAGE-REF           PIC X(16).
           05  ADJS-SETTLEMENT-DATE       PIC 9(8).
           05  ADJS-SETTLEMENT-DATE-R REDEFINES ADJS-SETTLEMENT-DATE.
               10  ADJS-YYYY  PIC 9(4).
               10  ADJS-MM    PIC 99.
               10  ADJS-DD    PIC 99.
           05  ADJS-EXPIRY-DATE           PIC 9(8).
           05  ADJS-EXPIRY-DATE-R REDEFINES ADJS-EXPIRY-DATE.
               10  ADJS-YYYY  PIC 9(4).
               10  ADJS-MM    PIC 99.
               10  ADJS-DD    PIC 99.
           05  ADJS-VESSEL-NAME           PIC X(40).
           05  ADJS-LINE-COUNT            PIC S9(9) COMP.
           05  ADJS-QUANTITY              PIC S9(9) COMP.
           05  ADJS-BROKER-REF            PIC X(14).
           05  ADJS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ADJS-CARGO-CLASS           PIC X(4).
           05  ADJS-REMARKS               PIC X(120).
           05  ADJS-CONTACT-EMAIL         PIC X(80).
           05  ADJS-EFFECTIVE-DATE        PIC 9(8).
           05  ADJS-EFFECTIVE-DATE-R REDEFINES ADJS-EFFECTIVE-DATE.
               10  ADJS-YYYY  PIC 9(4).
               10  ADJS-MM    PIC 99.
               10  ADJS-DD    PIC 99.
           05  ADJS-FILLER          PIC X(30).
