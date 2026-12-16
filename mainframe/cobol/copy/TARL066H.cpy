      * ==================================================================
      * COPYBOOK : TARL066H - AMER1LIABILITY TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARL066H.
           05  TARL-REC-TYPE        PIC X(2).
           05  TARL-TARIFF-NO             PIC X(12).
           05  TARL-LIABILITY-REF         PIC X(16).
           05  TARL-CARGO-CLASS           PIC X(4).
           05  TARL-PERIL-CODE            PIC X(4).
           05  TARL-APPROVED-FLAG         PIC X.
           05  TARL-CANCELLED-FLAG        PIC X.
           05  TARL-EFFECTIVE-DATE        PIC 9(8).
           05  TARL-EFFECTIVE-DATE-R REDEFINES TARL-EFFECTIVE-DATE.
               10  TARL-YYYY  PIC 9(4).
               10  TARL-MM    PIC 99.
               10  TARL-DD    PIC 99.
           05  TARL-QUANTITY              PIC S9(9) COMP.
           05  TARL-VESSEL-NAME           PIC X(40).
           05  TARL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TARL-SURVEYOR-REF          PIC X(12).
           05  TARL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TARL-STATUS-CODE           PIC X(3).
           05  TARL-CURRENCY-CODE         PIC X(3).
           05  TARL-FILLER          PIC X(33).
