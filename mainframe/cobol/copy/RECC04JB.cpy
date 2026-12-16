      * ==================================================================
      * COPYBOOK : RECC04JB - LEVANT CARGO RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECC04JB.
           05  RECC-REC-TYPE        PIC X(2).
           05  RECC-RECONCILIATION-NO     PIC X(12).
           05  RECC-CARGO-REF             PIC X(10).
           05  RECC-CURRENCY-CODE         PIC X(3).
           05  RECC-PORT-OF-LOADING       PIC X(5).
           05  RECC-PORT-OF-DISCHARGE     PIC X(5).
           05  RECC-LIEN-FLAG             PIC X.
           05  RECC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECC-STATUS-CODE           PIC X(3).
           05  RECC-SETTLEMENT-DATE       PIC 9(8).
           05  RECC-SETTLEMENT-DATE-R REDEFINES RECC-SETTLEMENT-DATE.
               10  RECC-YYYY  PIC 9(4).
               10  RECC-MM    PIC 99.
               10  RECC-DD    PIC 99.
           05  RECC-CANCELLED-FLAG        PIC X.
           05  RECC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECC-SURVEYOR-REF          PIC X(12).
           05  RECC-FILLER          PIC X(39).
