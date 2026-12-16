      * ==================================================================
      * COPYBOOK : CONC03GA - GULF CARGO CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONC03GA.
           05  CONC-REC-TYPE        PIC X(2).
           05  CONC-CONTAINER-NO          PIC X(12).
           05  CONC-CARGO-REF             PIC X(16).
           05  CONC-INSURED-NAME          PIC X(60).
           05  CONC-PORT-OF-LOADING       PIC X(5).
           05  CONC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONC-CONTACT-EMAIL         PIC X(80).
           05  CONC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONC-EFFECTIVE-DATE        PIC 9(8).
           05  CONC-EFFECTIVE-DATE-R REDEFINES CONC-EFFECTIVE-DATE.
               10  CONC-YYYY  PIC 9(4).
               10  CONC-MM    PIC 99.
               10  CONC-DD    PIC 99.
           05  CONC-PERIL-CODE            PIC X(4).
           05  CONC-UPDATED-TS            PIC X(26).
           05  CONC-FILLER          PIC X(26).
