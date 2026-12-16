      * ==================================================================
      * COPYBOOK : TARC05WH - APAC1CARGO TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARC05WH.
           05  TARC-REC-TYPE        PIC X(2).
           05  TARC-TARIFF-NO             PIC X(12).
           05  TARC-CARGO-REF             PIC X(12).
           05  TARC-PORT-OF-DISCHARGE     PIC X(5).
           05  TARC-CARGO-CLASS           PIC X(4).
           05  TARC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARC-EFFECTIVE-DATE        PIC 9(8).
           05  TARC-EFFECTIVE-DATE-R REDEFINES TARC-EFFECTIVE-DATE.
               10  TARC-YYYY  PIC 9(4).
               10  TARC-MM    PIC 99.
               10  TARC-DD    PIC 99.
           05  TARC-APPROVED-FLAG         PIC X.
           05  TARC-CREATED-TS            PIC X(26).
           05  TARC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TARC-VOYAGE-REF            PIC X(16).
           05  TARC-FILLER          PIC X(33).
