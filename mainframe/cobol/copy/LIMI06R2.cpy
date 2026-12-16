      * ==================================================================
      * COPYBOOK : LIMI06R2 - NORDIC1INLAND LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMI06R2.
           05  LIMI-REC-TYPE        PIC X(2).
           05  LIMI-LIMIT-NO              PIC X(12).
           05  LIMI-INLAND-REF            PIC X(16).
           05  LIMI-CURRENCY-CODE         PIC X(3).
           05  LIMI-COUNTRY-CODE          PIC X(2).
           05  LIMI-LINE-COUNT            PIC S9(9) COMP.
           05  LIMI-STATUS-CODE           PIC X(3).
           05  LIMI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMI-CANCELLED-FLAG        PIC X.
           05  LIMI-QUANTITY              PIC S9(9) COMP.
           05  LIMI-UPDATED-TS            PIC X(26).
           05  LIMI-SETTLEMENT-DATE       PIC 9(8).
           05  LIMI-SETTLEMENT-DATE-R REDEFINES LIMI-SETTLEMENT-DATE.
               10  LIMI-YYYY  PIC 9(4).
               10  LIMI-MM    PIC 99.
               10  LIMI-DD    PIC 99.
           05  LIMI-APPROVED-FLAG         PIC X.
           05  LIMI-REMARKS               PIC X(120).
           05  LIMI-CARGO-CLASS           PIC X(4).
           05  LIMI-FILLER          PIC X(30).
