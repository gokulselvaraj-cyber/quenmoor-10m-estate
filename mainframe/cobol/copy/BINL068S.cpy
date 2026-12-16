      * ==================================================================
      * COPYBOOK : BINL068S - AMER1LIABILITY BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINL068S.
           05  BINL-REC-TYPE        PIC X(2).
           05  BINL-BINDER-NO             PIC X(12).
           05  BINL-LIABILITY-REF         PIC X(16).
           05  BINL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINL-APPROVED-FLAG         PIC X.
           05  BINL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BINL-EFFECTIVE-DATE        PIC 9(8).
           05  BINL-EFFECTIVE-DATE-R REDEFINES BINL-EFFECTIVE-DATE.
               10  BINL-YYYY  PIC 9(4).
               10  BINL-MM    PIC 99.
               10  BINL-DD    PIC 99.
           05  BINL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BINL-SETTLEMENT-DATE       PIC 9(8).
           05  BINL-SETTLEMENT-DATE-R REDEFINES BINL-SETTLEMENT-DATE.
               10  BINL-YYYY  PIC 9(4).
               10  BINL-MM    PIC 99.
               10  BINL-DD    PIC 99.
           05  BINL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BINL-COUNTRY-CODE          PIC X(2).
           05  BINL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BINL-PORT-OF-DISCHARGE     PIC X(5).
           05  BINL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BINL-UPDATED-TS            PIC X(26).
           05  BINL-FILLER          PIC X(20).
