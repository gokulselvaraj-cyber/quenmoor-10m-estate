      * ==================================================================
      * COPYBOOK : RENS027H - AMER STORAGE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENS027H.
           05  RENS-REC-TYPE        PIC X(2).
           05  RENS-RENEWAL-NO            PIC X(12).
           05  RENS-STORAGE-REF           PIC X(10).
           05  RENS-CREATED-TS            PIC X(26).
           05  RENS-CARGO-CLASS           PIC X(4).
           05  RENS-EFFECTIVE-DATE        PIC 9(8).
           05  RENS-EFFECTIVE-DATE-R REDEFINES RENS-EFFECTIVE-DATE.
               10  RENS-YYYY  PIC 9(4).
               10  RENS-MM    PIC 99.
               10  RENS-DD    PIC 99.
           05  RENS-LINE-COUNT            PIC S9(9) COMP.
           05  RENS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RENS-PERIL-CODE            PIC X(4).
           05  RENS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RENS-PRIORITY              PIC S9(9) COMP.
           05  RENS-COUNTRY-CODE          PIC X(2).
           05  RENS-FILLER          PIC X(21).
