      * ==================================================================
      * COPYBOOK : REST050J - EMEA1TRANSIT RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REST050J.
           05  REST-REC-TYPE        PIC X(2).
           05  REST-RESERVE-NO            PIC X(12).
           05  REST-TRANSIT-REF           PIC X(12).
           05  REST-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  REST-TREATY-REF            PIC X(12).
           05  REST-CREATED-TS            PIC X(26).
           05  REST-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REST-SURVEYOR-REF          PIC X(12).
           05  REST-UPDATED-TS            PIC X(26).
           05  REST-EXPIRY-DATE           PIC 9(8).
           05  REST-EXPIRY-DATE-R REDEFINES REST-EXPIRY-DATE.
               10  REST-YYYY  PIC 9(4).
               10  REST-MM    PIC 99.
               10  REST-DD    PIC 99.
           05  REST-INSURED-NAME          PIC X(60).
           05  REST-CURRENCY-CODE         PIC X(3).
           05  REST-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  REST-LINE-COUNT            PIC S9(9) COMP.
           05  REST-FILLER          PIC X(35).
