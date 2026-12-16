      * ==================================================================
      * COPYBOOK : LIMI0532 - EMEA1INLAND LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMI0532.
           05  LIMI-REC-TYPE        PIC X(2).
           05  LIMI-LIMIT-NO              PIC X(12).
           05  LIMI-INLAND-REF            PIC X(10).
           05  LIMI-CURRENCY-CODE         PIC X(3).
           05  LIMI-INSURED-NAME          PIC X(60).
           05  LIMI-STATUS-CODE           PIC X(3).
           05  LIMI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMI-LIEN-FLAG             PIC X.
           05  LIMI-CREATED-TS            PIC X(26).
           05  LIMI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LIMI-EFFECTIVE-DATE        PIC 9(8).
           05  LIMI-EFFECTIVE-DATE-R REDEFINES LIMI-EFFECTIVE-DATE.
               10  LIMI-YYYY  PIC 9(4).
               10  LIMI-MM    PIC 99.
               10  LIMI-DD    PIC 99.
           05  LIMI-FILLER          PIC X(30).
