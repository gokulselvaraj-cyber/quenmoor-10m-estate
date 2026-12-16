      * ==================================================================
      * COPYBOOK : COMB005I - BROKER COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMB005I.
           05  COMB-REC-TYPE        PIC X(2).
           05  COMB-COMMISSION-NO         PIC X(12).
           05  COMB-BROKER-REF            PIC X(16).
           05  COMB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COMB-COUNTRY-CODE          PIC X(2).
           05  COMB-PORT-OF-DISCHARGE     PIC X(5).
           05  COMB-PRIORITY              PIC S9(9) COMP.
           05  COMB-CARGO-CLASS           PIC X(4).
           05  COMB-REMARKS               PIC X(120).
           05  COMB-CREATED-BY            PIC X(12).
           05  COMB-UPDATED-TS            PIC X(26).
           05  COMB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMB-EFFECTIVE-DATE        PIC 9(8).
           05  COMB-EFFECTIVE-DATE-R REDEFINES COMB-EFFECTIVE-DATE.
               10  COMB-YYYY  PIC 9(4).
               10  COMB-MM    PIC 99.
               10  COMB-DD    PIC 99.
           05  COMB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COMB-FILLER          PIC X(22).
