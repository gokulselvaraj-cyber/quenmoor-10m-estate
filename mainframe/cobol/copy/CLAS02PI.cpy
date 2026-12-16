      * ==================================================================
      * COPYBOOK : CLAS02PI - NORDIC STORAGE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAS02PI.
           05  CLAS-REC-TYPE        PIC X(2).
           05  CLAS-CLAUSE-NO             PIC X(12).
           05  CLAS-STORAGE-REF           PIC X(10).
           05  CLAS-CREATED-BY            PIC X(12).
           05  CLAS-EFFECTIVE-DATE        PIC 9(8).
           05  CLAS-EFFECTIVE-DATE-R REDEFINES CLAS-EFFECTIVE-DATE.
               10  CLAS-YYYY  PIC 9(4).
               10  CLAS-MM    PIC 99.
               10  CLAS-DD    PIC 99.
           05  CLAS-UPDATED-TS            PIC X(26).
           05  CLAS-BROKER-REF            PIC X(14).
           05  CLAS-TREATY-REF            PIC X(12).
           05  CLAS-CARGO-CLASS           PIC X(4).
           05  CLAS-CURRENCY-CODE         PIC X(3).
           05  CLAS-LINE-COUNT            PIC S9(9) COMP.
           05  CLAS-FILLER          PIC X(22).
