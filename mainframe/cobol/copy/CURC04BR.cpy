      * ==================================================================
      * COPYBOOK : CURC04BR - BALTIC CARGO CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURC04BR.
           05  CURC-REC-TYPE        PIC X(2).
           05  CURC-CURRENCY-NO           PIC X(12).
           05  CURC-CARGO-REF             PIC X(10).
           05  CURC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CURC-PERIL-CODE            PIC X(4).
           05  CURC-CURRENCY-CODE         PIC X(3).
           05  CURC-PORT-OF-LOADING       PIC X(5).
           05  CURC-CREATED-BY            PIC X(12).
           05  CURC-LINE-COUNT            PIC S9(9) COMP.
           05  CURC-SETTLEMENT-DATE       PIC 9(8).
           05  CURC-SETTLEMENT-DATE-R REDEFINES CURC-SETTLEMENT-DATE.
               10  CURC-YYYY  PIC 9(4).
               10  CURC-MM    PIC 99.
               10  CURC-DD    PIC 99.
           05  CURC-QUANTITY              PIC S9(9) COMP.
           05  CURC-INSURED-NAME          PIC X(60).
           05  CURC-FILLER          PIC X(31).
