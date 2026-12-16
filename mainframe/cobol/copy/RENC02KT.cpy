      * ==================================================================
      * COPYBOOK : RENC02KT - NORDIC CARGO RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENC02KT.
           05  RENC-REC-TYPE        PIC X(2).
           05  RENC-RENEWAL-NO            PIC X(12).
           05  RENC-CARGO-REF             PIC X(16).
           05  RENC-REMARKS               PIC X(120).
           05  RENC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RENC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENC-CANCELLED-FLAG        PIC X.
           05  RENC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RENC-EFFECTIVE-DATE        PIC 9(8).
           05  RENC-EFFECTIVE-DATE-R REDEFINES RENC-EFFECTIVE-DATE.
               10  RENC-YYYY  PIC 9(4).
               10  RENC-MM    PIC 99.
               10  RENC-DD    PIC 99.
           05  RENC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RENC-CARGO-CLASS           PIC X(4).
           05  RENC-BROKER-REF            PIC X(14).
           05  RENC-PORT-OF-DISCHARGE     PIC X(5).
           05  RENC-FILLER          PIC X(21).
