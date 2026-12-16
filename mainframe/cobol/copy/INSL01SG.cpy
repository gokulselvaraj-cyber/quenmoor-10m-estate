      * ==================================================================
      * COPYBOOK : INSL01SG - AMER LIABILITY INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSL01SG.
           05  INSL-REC-TYPE        PIC X(2).
           05  INSL-INSTALMENT-NO         PIC X(12).
           05  INSL-LIABILITY-REF         PIC X(16).
           05  INSL-BROKER-REF            PIC X(14).
           05  INSL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSL-CURRENCY-CODE         PIC X(3).
           05  INSL-PORT-OF-DISCHARGE     PIC X(5).
           05  INSL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSL-EFFECTIVE-DATE        PIC 9(8).
           05  INSL-EFFECTIVE-DATE-R REDEFINES INSL-EFFECTIVE-DATE.
               10  INSL-YYYY  PIC 9(4).
               10  INSL-MM    PIC 99.
               10  INSL-DD    PIC 99.
           05  INSL-FILLER          PIC X(32).
