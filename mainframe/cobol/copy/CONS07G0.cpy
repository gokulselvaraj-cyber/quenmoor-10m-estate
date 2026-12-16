      * ==================================================================
      * COPYBOOK : CONS07G0 - IBERIA1STORAGE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONS07G0.
           05  CONS-REC-TYPE        PIC X(2).
           05  CONS-CONDITION-NO          PIC X(12).
           05  CONS-STORAGE-REF           PIC X(16).
           05  CONS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONS-LINE-COUNT            PIC S9(9) COMP.
           05  CONS-QUANTITY              PIC S9(9) COMP.
           05  CONS-EFFECTIVE-DATE        PIC 9(8).
           05  CONS-EFFECTIVE-DATE-R REDEFINES CONS-EFFECTIVE-DATE.
               10  CONS-YYYY  PIC 9(4).
               10  CONS-MM    PIC 99.
               10  CONS-DD    PIC 99.
           05  CONS-PRIORITY              PIC S9(9) COMP.
           05  CONS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONS-FILLER          PIC X(16).
