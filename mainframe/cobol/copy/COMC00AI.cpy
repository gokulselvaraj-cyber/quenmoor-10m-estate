      * ==================================================================
      * COPYBOOK : COMC00AI - CARGO COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMC00AI.
           05  COMC-REC-TYPE        PIC X(2).
           05  COMC-COMMISSION-NO         PIC X(12).
           05  COMC-CARGO-REF             PIC X(16).
           05  COMC-INSURED-NAME          PIC X(60).
           05  COMC-EXPIRY-DATE           PIC 9(8).
           05  COMC-EXPIRY-DATE-R REDEFINES COMC-EXPIRY-DATE.
               10  COMC-YYYY  PIC 9(4).
               10  COMC-MM    PIC 99.
               10  COMC-DD    PIC 99.
           05  COMC-VESSEL-NAME           PIC X(40).
           05  COMC-PERIL-CODE            PIC X(4).
           05  COMC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COMC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMC-PORT-OF-LOADING       PIC X(5).
           05  COMC-QUANTITY              PIC S9(9) COMP.
           05  COMC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COMC-PORT-OF-DISCHARGE     PIC X(5).
           05  COMC-COUNTRY-CODE          PIC X(2).
           05  COMC-FILLER          PIC X(34).
