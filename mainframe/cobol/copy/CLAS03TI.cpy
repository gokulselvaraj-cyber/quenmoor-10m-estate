      * ==================================================================
      * COPYBOOK : CLAS03TI - GULF STORAGE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAS03TI.
           05  CLAS-REC-TYPE        PIC X(2).
           05  CLAS-CLAUSE-NO             PIC X(12).
           05  CLAS-STORAGE-REF           PIC X(12).
           05  CLAS-EFFECTIVE-DATE        PIC 9(8).
           05  CLAS-EFFECTIVE-DATE-R REDEFINES CLAS-EFFECTIVE-DATE.
               10  CLAS-YYYY  PIC 9(4).
               10  CLAS-MM    PIC 99.
               10  CLAS-DD    PIC 99.
           05  CLAS-COUNTRY-CODE          PIC X(2).
           05  CLAS-CREATED-TS            PIC X(26).
           05  CLAS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAS-CURRENCY-CODE         PIC X(3).
           05  CLAS-PERIL-CODE            PIC X(4).
           05  CLAS-PORT-OF-LOADING       PIC X(5).
           05  CLAS-LINE-COUNT            PIC S9(9) COMP.
           05  CLAS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAS-SURVEYOR-REF          PIC X(12).
           05  CLAS-REMARKS               PIC X(120).
           05  CLAS-VESSEL-NAME           PIC X(40).
           05  CLAS-FILLER          PIC X(22).
