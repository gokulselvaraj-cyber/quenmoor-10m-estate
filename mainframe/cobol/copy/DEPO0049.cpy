      * ==================================================================
      * COPYBOOK : DEPO0049 - OFFSHORE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPO0049.
           05  DEPO-REC-TYPE        PIC X(2).
           05  DEPO-DEPOT-NO              PIC X(12).
           05  DEPO-OFFSHORE-REF          PIC X(12).
           05  DEPO-SETTLEMENT-DATE       PIC 9(8).
           05  DEPO-SETTLEMENT-DATE-R REDEFINES DEPO-SETTLEMENT-DATE.
               10  DEPO-YYYY  PIC 9(4).
               10  DEPO-MM    PIC 99.
               10  DEPO-DD    PIC 99.
           05  DEPO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEPO-QUANTITY              PIC S9(9) COMP.
           05  DEPO-PORT-OF-LOADING       PIC X(5).
           05  DEPO-PERIL-CODE            PIC X(4).
           05  DEPO-STATUS-CODE           PIC X(3).
           05  DEPO-CARGO-CLASS           PIC X(4).
           05  DEPO-LINE-COUNT            PIC S9(9) COMP.
           05  DEPO-FILLER          PIC X(25).
