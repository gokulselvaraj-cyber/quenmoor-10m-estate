      * ==================================================================
      * COPYBOOK : LIMI0032 - INLAND LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMI0032.
           05  LIMI-REC-TYPE        PIC X(2).
           05  LIMI-LIMIT-NO              PIC X(12).
           05  LIMI-INLAND-REF            PIC X(10).
           05  LIMI-BROKER-REF            PIC X(14).
           05  LIMI-CURRENCY-CODE         PIC X(3).
           05  LIMI-INSURED-NAME          PIC X(60).
           05  LIMI-EXPIRY-DATE           PIC 9(8).
           05  LIMI-EXPIRY-DATE-R REDEFINES LIMI-EXPIRY-DATE.
               10  LIMI-YYYY  PIC 9(4).
               10  LIMI-MM    PIC 99.
               10  LIMI-DD    PIC 99.
           05  LIMI-PORT-OF-DISCHARGE     PIC X(5).
           05  LIMI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LIMI-APPROVED-FLAG         PIC X.
           05  LIMI-TREATY-REF            PIC X(12).
           05  LIMI-PRIORITY              PIC S9(9) COMP.
           05  LIMI-CREATED-BY            PIC X(12).
           05  LIMI-STATUS-CODE           PIC X(3).
           05  LIMI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LIMI-FILLER          PIC X(30).
