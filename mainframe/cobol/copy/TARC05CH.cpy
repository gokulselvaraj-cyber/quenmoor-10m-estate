      * ==================================================================
      * COPYBOOK : TARC05CH - EMEA1CARGO TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARC05CH.
           05  TARC-REC-TYPE        PIC X(2).
           05  TARC-TARIFF-NO             PIC X(12).
           05  TARC-CARGO-REF             PIC X(16).
           05  TARC-LIEN-FLAG             PIC X.
           05  TARC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TARC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TARC-CANCELLED-FLAG        PIC X.
           05  TARC-PRIORITY              PIC S9(9) COMP.
           05  TARC-VESSEL-NAME           PIC X(40).
           05  TARC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TARC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TARC-EFFECTIVE-DATE        PIC 9(8).
           05  TARC-EFFECTIVE-DATE-R REDEFINES TARC-EFFECTIVE-DATE.
               10  TARC-YYYY  PIC 9(4).
               10  TARC-MM    PIC 99.
               10  TARC-DD    PIC 99.
           05  TARC-FILLER          PIC X(33).
