      * ==================================================================
      * COPYBOOK : DOCC03WO - BALTIC CARGO DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCC03WO.
           05  DOCC-REC-TYPE        PIC X(2).
           05  DOCC-DOCUMENT-NO           PIC X(12).
           05  DOCC-CARGO-REF             PIC X(12).
           05  DOCC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DOCC-PORT-OF-LOADING       PIC X(5).
           05  DOCC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCC-SETTLEMENT-DATE       PIC 9(8).
           05  DOCC-SETTLEMENT-DATE-R REDEFINES DOCC-SETTLEMENT-DATE.
               10  DOCC-YYYY  PIC 9(4).
               10  DOCC-MM    PIC 99.
               10  DOCC-DD    PIC 99.
           05  DOCC-COUNTRY-CODE          PIC X(2).
           05  DOCC-LINE-COUNT            PIC S9(9) COMP.
           05  DOCC-CARGO-CLASS           PIC X(4).
           05  DOCC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DOCC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCC-EFFECTIVE-DATE        PIC 9(8).
           05  DOCC-EFFECTIVE-DATE-R REDEFINES DOCC-EFFECTIVE-DATE.
               10  DOCC-YYYY  PIC 9(4).
               10  DOCC-MM    PIC 99.
               10  DOCC-DD    PIC 99.
           05  DOCC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DOCC-PERIL-CODE            PIC X(4).
           05  DOCC-FILLER          PIC X(16).
