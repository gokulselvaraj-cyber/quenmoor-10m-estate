      * ==================================================================
      * COPYBOOK : LIMI05N2 - APAC1INLAND LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMI05N2.
           05  LIMI-REC-TYPE        PIC X(2).
           05  LIMI-LIMIT-NO              PIC X(12).
           05  LIMI-INLAND-REF            PIC X(10).
           05  LIMI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LIMI-PRIORITY              PIC S9(9) COMP.
           05  LIMI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMI-CANCELLED-FLAG        PIC X.
           05  LIMI-PORT-OF-DISCHARGE     PIC X(5).
           05  LIMI-EFFECTIVE-DATE        PIC 9(8).
           05  LIMI-EFFECTIVE-DATE-R REDEFINES LIMI-EFFECTIVE-DATE.
               10  LIMI-YYYY  PIC 9(4).
               10  LIMI-MM    PIC 99.
               10  LIMI-DD    PIC 99.
           05  LIMI-CREATED-TS            PIC X(26).
           05  LIMI-LINE-COUNT            PIC S9(9) COMP.
           05  LIMI-CARGO-CLASS           PIC X(4).
           05  LIMI-FILLER          PIC X(30).
