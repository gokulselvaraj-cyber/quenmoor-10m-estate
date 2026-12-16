      * ==================================================================
      * COPYBOOK : MANS01WN - AMER STORAGE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANS01WN.
           05  MANS-REC-TYPE        PIC X(2).
           05  MANS-MANIFEST-NO           PIC X(12).
           05  MANS-STORAGE-REF           PIC X(12).
           05  MANS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  MANS-CREATED-BY            PIC X(12).
           05  MANS-CURRENCY-CODE         PIC X(3).
           05  MANS-EFFECTIVE-DATE        PIC 9(8).
           05  MANS-EFFECTIVE-DATE-R REDEFINES MANS-EFFECTIVE-DATE.
               10  MANS-YYYY  PIC 9(4).
               10  MANS-MM    PIC 99.
               10  MANS-DD    PIC 99.
           05  MANS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANS-UPDATED-TS            PIC X(26).
           05  MANS-CARGO-CLASS           PIC X(4).
           05  MANS-FILLER          PIC X(39).
