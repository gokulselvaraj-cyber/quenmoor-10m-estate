      * ==================================================================
      * COPYBOOK : CARP087W - GULF1PROJECT CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARP087W.
           05  CARP-REC-TYPE        PIC X(2).
           05  CARP-CARRIER-NO            PIC X(12).
           05  CARP-PROJECT-REF           PIC X(12).
           05  CARP-UPDATED-TS            PIC X(26).
           05  CARP-EFFECTIVE-DATE        PIC 9(8).
           05  CARP-EFFECTIVE-DATE-R REDEFINES CARP-EFFECTIVE-DATE.
               10  CARP-YYYY  PIC 9(4).
               10  CARP-MM    PIC 99.
               10  CARP-DD    PIC 99.
           05  CARP-VOYAGE-REF            PIC X(16).
           05  CARP-CREATED-TS            PIC X(26).
           05  CARP-LINE-COUNT            PIC S9(9) COMP.
           05  CARP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CARP-PRIORITY              PIC S9(9) COMP.
           05  CARP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CARP-CARGO-CLASS           PIC X(4).
           05  CARP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARP-SETTLEMENT-DATE       PIC 9(8).
           05  CARP-SETTLEMENT-DATE-R REDEFINES CARP-SETTLEMENT-DATE.
               10  CARP-YYYY  PIC 9(4).
               10  CARP-MM    PIC 99.
               10  CARP-DD    PIC 99.
           05  CARP-FILLER          PIC X(36).
