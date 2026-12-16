      * ==================================================================
      * COPYBOOK : BINS065G - AMER1STORAGE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINS065G.
           05  BINS-REC-TYPE        PIC X(2).
           05  BINS-BINDER-NO             PIC X(12).
           05  BINS-STORAGE-REF           PIC X(10).
           05  BINS-LINE-COUNT            PIC S9(9) COMP.
           05  BINS-CREATED-BY            PIC X(12).
           05  BINS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BINS-PERIL-CODE            PIC X(4).
           05  BINS-TREATY-REF            PIC X(12).
           05  BINS-INSURED-NAME          PIC X(60).
           05  BINS-STATUS-CODE           PIC X(3).
           05  BINS-EXPIRY-DATE           PIC 9(8).
           05  BINS-EXPIRY-DATE-R REDEFINES BINS-EXPIRY-DATE.
               10  BINS-YYYY  PIC 9(4).
               10  BINS-MM    PIC 99.
               10  BINS-DD    PIC 99.
           05  BINS-EFFECTIVE-DATE        PIC 9(8).
           05  BINS-EFFECTIVE-DATE-R REDEFINES BINS-EFFECTIVE-DATE.
               10  BINS-YYYY  PIC 9(4).
               10  BINS-MM    PIC 99.
               10  BINS-DD    PIC 99.
           05  BINS-COUNTRY-CODE          PIC X(2).
           05  BINS-FILLER          PIC X(20).
