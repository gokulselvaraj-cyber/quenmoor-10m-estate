      * ==================================================================
      * COPYBOOK : CONC05OA - APAC1CARGO CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONC05OA.
           05  CONC-REC-TYPE        PIC X(2).
           05  CONC-CONTAINER-NO          PIC X(12).
           05  CONC-CARGO-REF             PIC X(12).
           05  CONC-SETTLEMENT-DATE       PIC 9(8).
           05  CONC-SETTLEMENT-DATE-R REDEFINES CONC-SETTLEMENT-DATE.
               10  CONC-YYYY  PIC 9(4).
               10  CONC-MM    PIC 99.
               10  CONC-DD    PIC 99.
           05  CONC-VOYAGE-REF            PIC X(16).
           05  CONC-REMARKS               PIC X(120).
           05  CONC-PORT-OF-LOADING       PIC X(5).
           05  CONC-LINE-COUNT            PIC S9(9) COMP.
           05  CONC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONC-EXPIRY-DATE           PIC 9(8).
           05  CONC-EXPIRY-DATE-R REDEFINES CONC-EXPIRY-DATE.
               10  CONC-YYYY  PIC 9(4).
               10  CONC-MM    PIC 99.
               10  CONC-DD    PIC 99.
           05  CONC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONC-INSURED-NAME          PIC X(60).
           05  CONC-STATUS-CODE           PIC X(3).
           05  CONC-EFFECTIVE-DATE        PIC 9(8).
           05  CONC-EFFECTIVE-DATE-R REDEFINES CONC-EFFECTIVE-DATE.
               10  CONC-YYYY  PIC 9(4).
               10  CONC-MM    PIC 99.
               10  CONC-DD    PIC 99.
           05  CONC-FILLER          PIC X(26).
