      * ==================================================================
      * COPYBOOK : EXCC07RP - IBERIA1CARGO EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCC07RP.
           05  EXCC-REC-TYPE        PIC X(2).
           05  EXCC-EXCLUSION-NO          PIC X(12).
           05  EXCC-CARGO-REF             PIC X(16).
           05  EXCC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCC-LINE-COUNT            PIC S9(9) COMP.
           05  EXCC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCC-LIEN-FLAG             PIC X.
           05  EXCC-REMARKS               PIC X(120).
           05  EXCC-CREATED-TS            PIC X(26).
           05  EXCC-VESSEL-NAME           PIC X(40).
           05  EXCC-APPROVED-FLAG         PIC X.
           05  EXCC-TREATY-REF            PIC X(12).
           05  EXCC-EFFECTIVE-DATE        PIC 9(8).
           05  EXCC-EFFECTIVE-DATE-R REDEFINES EXCC-EFFECTIVE-DATE.
               10  EXCC-YYYY  PIC 9(4).
               10  EXCC-MM    PIC 99.
               10  EXCC-DD    PIC 99.
           05  EXCC-VOYAGE-REF            PIC X(16).
           05  EXCC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCC-FILLER          PIC X(29).
