      * ==================================================================
      * COPYBOOK : RETP038K - IBERIA PROJECT RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETP038K.
           05  RETP-REC-TYPE        PIC X(2).
           05  RETP-RETROCESSION-NO       PIC X(12).
           05  RETP-PROJECT-REF           PIC X(12).
           05  RETP-CURRENCY-CODE         PIC X(3).
           05  RETP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RETP-EXPIRY-DATE           PIC 9(8).
           05  RETP-EXPIRY-DATE-R REDEFINES RETP-EXPIRY-DATE.
               10  RETP-YYYY  PIC 9(4).
               10  RETP-MM    PIC 99.
               10  RETP-DD    PIC 99.
           05  RETP-CREATED-BY            PIC X(12).
           05  RETP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETP-TREATY-REF            PIC X(12).
           05  RETP-UPDATED-TS            PIC X(26).
           05  RETP-CARGO-CLASS           PIC X(4).
           05  RETP-FILLER          PIC X(36).
