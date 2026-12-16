      * ==================================================================
      * COPYBOOK : EXCO06M1 - AMER1OFFSHORE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCO06M1.
           05  EXCO-REC-TYPE        PIC X(2).
           05  EXCO-EXCLUSION-NO          PIC X(12).
           05  EXCO-OFFSHORE-REF          PIC X(10).
           05  EXCO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCO-LINE-COUNT            PIC S9(9) COMP.
           05  EXCO-EFFECTIVE-DATE        PIC 9(8).
           05  EXCO-EFFECTIVE-DATE-R REDEFINES EXCO-EFFECTIVE-DATE.
               10  EXCO-YYYY  PIC 9(4).
               10  EXCO-MM    PIC 99.
               10  EXCO-DD    PIC 99.
           05  EXCO-TREATY-REF            PIC X(12).
           05  EXCO-CREATED-TS            PIC X(26).
           05  EXCO-PRIORITY              PIC S9(9) COMP.
           05  EXCO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCO-FILLER          PIC X(17).
