      * ==================================================================
      * COPYBOOK : ROUL00V0 - EMEA LIABILITY ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUL00V0.
           05  ROUL-REC-TYPE        PIC X(2).
           05  ROUL-ROUTE-NO              PIC X(12).
           05  ROUL-LIABILITY-REF         PIC X(16).
           05  ROUL-BROKER-REF            PIC X(14).
           05  ROUL-CONTACT-EMAIL         PIC X(80).
           05  ROUL-CREATED-TS            PIC X(26).
           05  ROUL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUL-LINE-COUNT            PIC S9(9) COMP.
           05  ROUL-EFFECTIVE-DATE        PIC 9(8).
           05  ROUL-EFFECTIVE-DATE-R REDEFINES ROUL-EFFECTIVE-DATE.
               10  ROUL-YYYY  PIC 9(4).
               10  ROUL-MM    PIC 99.
               10  ROUL-DD    PIC 99.
           05  ROUL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ROUL-FILLER          PIC X(28).
