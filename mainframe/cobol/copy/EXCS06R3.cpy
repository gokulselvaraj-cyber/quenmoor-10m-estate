      * ==================================================================
      * COPYBOOK : EXCS06R3 - NORDIC1STORAGE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCS06R3.
           05  EXCS-REC-TYPE        PIC X(2).
           05  EXCS-EXCESS-NO             PIC X(12).
           05  EXCS-STORAGE-REF           PIC X(16).
           05  EXCS-EFFECTIVE-DATE        PIC 9(8).
           05  EXCS-EFFECTIVE-DATE-R REDEFINES EXCS-EFFECTIVE-DATE.
               10  EXCS-YYYY  PIC 9(4).
               10  EXCS-MM    PIC 99.
               10  EXCS-DD    PIC 99.
           05  EXCS-CARGO-CLASS           PIC X(4).
           05  EXCS-SURVEYOR-REF          PIC X(12).
           05  EXCS-INSURED-NAME          PIC X(60).
           05  EXCS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCS-CREATED-TS            PIC X(26).
           05  EXCS-APPROVED-FLAG         PIC X.
           05  EXCS-FILLER          PIC X(31).
