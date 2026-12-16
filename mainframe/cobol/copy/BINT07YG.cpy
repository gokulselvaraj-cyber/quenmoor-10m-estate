      * ==================================================================
      * COPYBOOK : BINT07YG - GULF1TRANSIT BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINT07YG.
           05  BINT-REC-TYPE        PIC X(2).
           05  BINT-BINDER-NO             PIC X(12).
           05  BINT-TRANSIT-REF           PIC X(10).
           05  BINT-CONTACT-EMAIL         PIC X(80).
           05  BINT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BINT-VESSEL-NAME           PIC X(40).
           05  BINT-COUNTRY-CODE          PIC X(2).
           05  BINT-CANCELLED-FLAG        PIC X.
           05  BINT-STATUS-CODE           PIC X(3).
           05  BINT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BINT-EFFECTIVE-DATE        PIC 9(8).
           05  BINT-EFFECTIVE-DATE-R REDEFINES BINT-EFFECTIVE-DATE.
               10  BINT-YYYY  PIC 9(4).
               10  BINT-MM    PIC 99.
               10  BINT-DD    PIC 99.
           05  BINT-SETTLEMENT-DATE       PIC 9(8).
           05  BINT-SETTLEMENT-DATE-R REDEFINES BINT-SETTLEMENT-DATE.
               10  BINT-YYYY  PIC 9(4).
               10  BINT-MM    PIC 99.
               10  BINT-DD    PIC 99.
           05  BINT-REMARKS               PIC X(120).
           05  BINT-LINE-COUNT            PIC S9(9) COMP.
           05  BINT-FILLER          PIC X(32).
