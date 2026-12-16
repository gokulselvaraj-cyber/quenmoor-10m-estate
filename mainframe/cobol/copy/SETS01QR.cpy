      * ==================================================================
      * COPYBOOK : SETS01QR - AMER STORAGE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETS01QR.
           05  SETS-REC-TYPE        PIC X(2).
           05  SETS-SETTLEMENT-NO         PIC X(12).
           05  SETS-STORAGE-REF           PIC X(16).
           05  SETS-CARGO-CLASS           PIC X(4).
           05  SETS-EXPIRY-DATE           PIC 9(8).
           05  SETS-EXPIRY-DATE-R REDEFINES SETS-EXPIRY-DATE.
               10  SETS-YYYY  PIC 9(4).
               10  SETS-MM    PIC 99.
               10  SETS-DD    PIC 99.
           05  SETS-EFFECTIVE-DATE        PIC 9(8).
           05  SETS-EFFECTIVE-DATE-R REDEFINES SETS-EFFECTIVE-DATE.
               10  SETS-YYYY  PIC 9(4).
               10  SETS-MM    PIC 99.
               10  SETS-DD    PIC 99.
           05  SETS-UPDATED-TS            PIC X(26).
           05  SETS-LINE-COUNT            PIC S9(9) COMP.
           05  SETS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETS-CANCELLED-FLAG        PIC X.
           05  SETS-TREATY-REF            PIC X(12).
           05  SETS-SURVEYOR-REF          PIC X(12).
           05  SETS-FILLER          PIC X(19).
