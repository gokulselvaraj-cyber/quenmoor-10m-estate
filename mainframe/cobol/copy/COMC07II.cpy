      * ==================================================================
      * COPYBOOK : COMC07II - IBERIA1CARGO COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMC07II.
           05  COMC-REC-TYPE        PIC X(2).
           05  COMC-COMMISSION-NO         PIC X(12).
           05  COMC-CARGO-REF             PIC X(12).
           05  COMC-CANCELLED-FLAG        PIC X.
           05  COMC-EXPIRY-DATE           PIC 9(8).
           05  COMC-EXPIRY-DATE-R REDEFINES COMC-EXPIRY-DATE.
               10  COMC-YYYY  PIC 9(4).
               10  COMC-MM    PIC 99.
               10  COMC-DD    PIC 99.
           05  COMC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMC-CREATED-TS            PIC X(26).
           05  COMC-STATUS-CODE           PIC X(3).
           05  COMC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COMC-LINE-COUNT            PIC S9(9) COMP.
           05  COMC-REMARKS               PIC X(120).
           05  COMC-FILLER          PIC X(34).
