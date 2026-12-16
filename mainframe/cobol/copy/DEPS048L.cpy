      * ==================================================================
      * COPYBOOK : DEPS048L - BALTIC STORAGE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPS048L.
           05  DEPS-REC-TYPE        PIC X(2).
           05  DEPS-DEPOT-NO              PIC X(12).
           05  DEPS-STORAGE-REF           PIC X(12).
           05  DEPS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEPS-SURVEYOR-REF          PIC X(12).
           05  DEPS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPS-LINE-COUNT            PIC S9(9) COMP.
           05  DEPS-EFFECTIVE-DATE        PIC 9(8).
           05  DEPS-EFFECTIVE-DATE-R REDEFINES DEPS-EFFECTIVE-DATE.
               10  DEPS-YYYY  PIC 9(4).
               10  DEPS-MM    PIC 99.
               10  DEPS-DD    PIC 99.
           05  DEPS-PORT-OF-LOADING       PIC X(5).
           05  DEPS-PERIL-CODE            PIC X(4).
           05  DEPS-CURRENCY-CODE         PIC X(3).
           05  DEPS-FILLER          PIC X(37).
