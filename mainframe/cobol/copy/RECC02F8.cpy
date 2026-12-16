      * ==================================================================
      * COPYBOOK : RECC02F8 - NORDIC CARGO RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECC02F8.
           05  RECC-REC-TYPE        PIC X(2).
           05  RECC-RECOVERY-NO           PIC X(12).
           05  RECC-CARGO-REF             PIC X(10).
           05  RECC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECC-PORT-OF-DISCHARGE     PIC X(5).
           05  RECC-SETTLEMENT-DATE       PIC 9(8).
           05  RECC-SETTLEMENT-DATE-R REDEFINES RECC-SETTLEMENT-DATE.
               10  RECC-YYYY  PIC 9(4).
               10  RECC-MM    PIC 99.
               10  RECC-DD    PIC 99.
           05  RECC-PORT-OF-LOADING       PIC X(5).
           05  RECC-QUANTITY              PIC S9(9) COMP.
           05  RECC-CURRENCY-CODE         PIC X(3).
           05  RECC-EFFECTIVE-DATE        PIC 9(8).
           05  RECC-EFFECTIVE-DATE-R REDEFINES RECC-EFFECTIVE-DATE.
               10  RECC-YYYY  PIC 9(4).
               10  RECC-MM    PIC 99.
               10  RECC-DD    PIC 99.
           05  RECC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECC-CREATED-BY            PIC X(12).
           05  RECC-FILLER          PIC X(36).
