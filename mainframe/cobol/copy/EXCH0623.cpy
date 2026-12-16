      * ==================================================================
      * COPYBOOK : EXCH0623 - APAC1HULL EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCH0623.
           05  EXCH-REC-TYPE        PIC X(2).
           05  EXCH-EXCESS-NO             PIC X(12).
           05  EXCH-HULL-REF              PIC X(16).
           05  EXCH-QUANTITY              PIC S9(9) COMP.
           05  EXCH-APPROVED-FLAG         PIC X.
           05  EXCH-EXPIRY-DATE           PIC 9(8).
           05  EXCH-EXPIRY-DATE-R REDEFINES EXCH-EXPIRY-DATE.
               10  EXCH-YYYY  PIC 9(4).
               10  EXCH-MM    PIC 99.
               10  EXCH-DD    PIC 99.
           05  EXCH-SURVEYOR-REF          PIC X(12).
           05  EXCH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCH-SETTLEMENT-DATE       PIC 9(8).
           05  EXCH-SETTLEMENT-DATE-R REDEFINES EXCH-SETTLEMENT-DATE.
               10  EXCH-YYYY  PIC 9(4).
               10  EXCH-MM    PIC 99.
               10  EXCH-DD    PIC 99.
           05  EXCH-FILLER          PIC X(19).
