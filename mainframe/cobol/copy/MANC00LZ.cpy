      * ==================================================================
      * COPYBOOK : MANC00LZ - EMEA CARGO MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANC00LZ.
           05  MANC-REC-TYPE        PIC X(2).
           05  MANC-MANIFEST-NO           PIC X(12).
           05  MANC-CARGO-REF             PIC X(10).
           05  MANC-CREATED-BY            PIC X(12).
           05  MANC-COUNTRY-CODE          PIC X(2).
           05  MANC-EFFECTIVE-DATE        PIC 9(8).
           05  MANC-EFFECTIVE-DATE-R REDEFINES MANC-EFFECTIVE-DATE.
               10  MANC-YYYY  PIC 9(4).
               10  MANC-MM    PIC 99.
               10  MANC-DD    PIC 99.
           05  MANC-CANCELLED-FLAG        PIC X.
           05  MANC-TREATY-REF            PIC X(12).
           05  MANC-LINE-COUNT            PIC S9(9) COMP.
           05  MANC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  MANC-APPROVED-FLAG         PIC X.
           05  MANC-FILLER          PIC X(39).
