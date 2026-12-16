      * ==================================================================
      * COPYBOOK : LIMI00N2 - EMEA INLAND LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMI00N2.
           05  LIMI-REC-TYPE        PIC X(2).
           05  LIMI-LIMIT-NO              PIC X(12).
           05  LIMI-INLAND-REF            PIC X(10).
           05  LIMI-VOYAGE-REF            PIC X(16).
           05  LIMI-EXPIRY-DATE           PIC 9(8).
           05  LIMI-EXPIRY-DATE-R REDEFINES LIMI-EXPIRY-DATE.
               10  LIMI-YYYY  PIC 9(4).
               10  LIMI-MM    PIC 99.
               10  LIMI-DD    PIC 99.
           05  LIMI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIMI-PRIORITY              PIC S9(9) COMP.
           05  LIMI-CREATED-TS            PIC X(26).
           05  LIMI-LINE-COUNT            PIC S9(9) COMP.
           05  LIMI-SURVEYOR-REF          PIC X(12).
           05  LIMI-APPROVED-FLAG         PIC X.
           05  LIMI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMI-FILLER          PIC X(30).
