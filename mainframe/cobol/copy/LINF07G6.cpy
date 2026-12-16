      * ==================================================================
      * COPYBOOK : LINF07G6 - IBERIA1FLEET LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINF07G6.
           05  LINF-REC-TYPE        PIC X(2).
           05  LINF-LINESLIP-NO           PIC X(12).
           05  LINF-FLEET-REF             PIC X(12).
           05  LINF-REMARKS               PIC X(120).
           05  LINF-SETTLEMENT-DATE       PIC 9(8).
           05  LINF-SETTLEMENT-DATE-R REDEFINES LINF-SETTLEMENT-DATE.
               10  LINF-YYYY  PIC 9(4).
               10  LINF-MM    PIC 99.
               10  LINF-DD    PIC 99.
           05  LINF-EFFECTIVE-DATE        PIC 9(8).
           05  LINF-EFFECTIVE-DATE-R REDEFINES LINF-EFFECTIVE-DATE.
               10  LINF-YYYY  PIC 9(4).
               10  LINF-MM    PIC 99.
               10  LINF-DD    PIC 99.
           05  LINF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LINF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINF-VOYAGE-REF            PIC X(16).
           05  LINF-CANCELLED-FLAG        PIC X.
           05  LINF-FILLER          PIC X(22).
