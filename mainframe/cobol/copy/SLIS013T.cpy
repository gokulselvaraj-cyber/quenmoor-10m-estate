      * ==================================================================
      * COPYBOOK : SLIS013T - EMEA STORAGE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIS013T.
           05  SLIS-REC-TYPE        PIC X(2).
           05  SLIS-SLIP-NO               PIC X(12).
           05  SLIS-STORAGE-REF           PIC X(10).
           05  SLIS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SLIS-CARGO-CLASS           PIC X(4).
           05  SLIS-CANCELLED-FLAG        PIC X.
           05  SLIS-VESSEL-NAME           PIC X(40).
           05  SLIS-CURRENCY-CODE         PIC X(3).
           05  SLIS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SLIS-SURVEYOR-REF          PIC X(12).
           05  SLIS-REMARKS               PIC X(120).
           05  SLIS-PERIL-CODE            PIC X(4).
           05  SLIS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIS-EFFECTIVE-DATE        PIC 9(8).
           05  SLIS-EFFECTIVE-DATE-R REDEFINES SLIS-EFFECTIVE-DATE.
               10  SLIS-YYYY  PIC 9(4).
               10  SLIS-MM    PIC 99.
               10  SLIS-DD    PIC 99.
           05  SLIS-FILLER          PIC X(33).
