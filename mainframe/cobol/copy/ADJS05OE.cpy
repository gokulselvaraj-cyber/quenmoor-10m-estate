      * ==================================================================
      * COPYBOOK : ADJS05OE - APAC1STORAGE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJS05OE.
           05  ADJS-REC-TYPE        PIC X(2).
           05  ADJS-ADJUSTER-NO           PIC X(12).
           05  ADJS-STORAGE-REF           PIC X(16).
           05  ADJS-APPROVED-FLAG         PIC X.
           05  ADJS-EXPIRY-DATE           PIC 9(8).
           05  ADJS-EXPIRY-DATE-R REDEFINES ADJS-EXPIRY-DATE.
               10  ADJS-YYYY  PIC 9(4).
               10  ADJS-MM    PIC 99.
               10  ADJS-DD    PIC 99.
           05  ADJS-LINE-COUNT            PIC S9(9) COMP.
           05  ADJS-CREATED-TS            PIC X(26).
           05  ADJS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ADJS-CARGO-CLASS           PIC X(4).
           05  ADJS-COUNTRY-CODE          PIC X(2).
           05  ADJS-FILLER          PIC X(30).
