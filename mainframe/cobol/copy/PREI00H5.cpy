      * ==================================================================
      * COPYBOOK : PREI00H5 - INLAND PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREI00H5.
           05  PREI-REC-TYPE        PIC X(2).
           05  PREI-PREMIUM-NO            PIC X(12).
           05  PREI-INLAND-REF            PIC X(16).
           05  PREI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PREI-BROKER-REF            PIC X(14).
           05  PREI-EFFECTIVE-DATE        PIC 9(8).
           05  PREI-EFFECTIVE-DATE-R REDEFINES PREI-EFFECTIVE-DATE.
               10  PREI-YYYY  PIC 9(4).
               10  PREI-MM    PIC 99.
               10  PREI-DD    PIC 99.
           05  PREI-CURRENCY-CODE         PIC X(3).
           05  PREI-TREATY-REF            PIC X(12).
           05  PREI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PREI-UPDATED-TS            PIC X(26).
           05  PREI-FILLER          PIC X(33).
