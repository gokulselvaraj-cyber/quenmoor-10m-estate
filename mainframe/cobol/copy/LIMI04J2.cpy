      * ==================================================================
      * COPYBOOK : LIMI04J2 - LEVANT INLAND LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMI04J2.
           05  LIMI-REC-TYPE        PIC X(2).
           05  LIMI-LIMIT-NO              PIC X(12).
           05  LIMI-INLAND-REF            PIC X(10).
           05  LIMI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LIMI-INSURED-NAME          PIC X(60).
           05  LIMI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIMI-BROKER-REF            PIC X(14).
           05  LIMI-SETTLEMENT-DATE       PIC 9(8).
           05  LIMI-SETTLEMENT-DATE-R REDEFINES LIMI-SETTLEMENT-DATE.
               10  LIMI-YYYY  PIC 9(4).
               10  LIMI-MM    PIC 99.
               10  LIMI-DD    PIC 99.
           05  LIMI-LINE-COUNT            PIC S9(9) COMP.
           05  LIMI-CURRENCY-CODE         PIC X(3).
           05  LIMI-FILLER          PIC X(30).
