      * ==================================================================
      * COPYBOOK : RENL03ET - GULF LIABILITY RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENL03ET.
           05  RENL-REC-TYPE        PIC X(2).
           05  RENL-RENEWAL-NO            PIC X(12).
           05  RENL-LIABILITY-REF         PIC X(10).
           05  RENL-CARGO-CLASS           PIC X(4).
           05  RENL-INSURED-NAME          PIC X(60).
           05  RENL-EFFECTIVE-DATE        PIC 9(8).
           05  RENL-EFFECTIVE-DATE-R REDEFINES RENL-EFFECTIVE-DATE.
               10  RENL-YYYY  PIC 9(4).
               10  RENL-MM    PIC 99.
               10  RENL-DD    PIC 99.
           05  RENL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RENL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RENL-PORT-OF-DISCHARGE     PIC X(5).
           05  RENL-VOYAGE-REF            PIC X(16).
           05  RENL-CANCELLED-FLAG        PIC X.
           05  RENL-CREATED-BY            PIC X(12).
           05  RENL-LINE-COUNT            PIC S9(9) COMP.
           05  RENL-FILLER          PIC X(21).
