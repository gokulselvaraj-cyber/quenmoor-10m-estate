      * ==================================================================
      * COPYBOOK : LEDC0271 - AMER CARGO LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDC0271.
           05  LEDC-REC-TYPE        PIC X(2).
           05  LEDC-LEDGER-NO             PIC X(12).
           05  LEDC-CARGO-REF             PIC X(10).
           05  LEDC-EFFECTIVE-DATE        PIC 9(8).
           05  LEDC-EFFECTIVE-DATE-R REDEFINES LEDC-EFFECTIVE-DATE.
               10  LEDC-YYYY  PIC 9(4).
               10  LEDC-MM    PIC 99.
               10  LEDC-DD    PIC 99.
           05  LEDC-PORT-OF-DISCHARGE     PIC X(5).
           05  LEDC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LEDC-VOYAGE-REF            PIC X(16).
           05  LEDC-SURVEYOR-REF          PIC X(12).
           05  LEDC-CREATED-TS            PIC X(26).
           05  LEDC-EXPIRY-DATE           PIC 9(8).
           05  LEDC-EXPIRY-DATE-R REDEFINES LEDC-EXPIRY-DATE.
               10  LEDC-YYYY  PIC 9(4).
               10  LEDC-MM    PIC 99.
               10  LEDC-DD    PIC 99.
           05  LEDC-CARGO-CLASS           PIC X(4).
           05  LEDC-UPDATED-TS            PIC X(26).
           05  LEDC-COUNTRY-CODE          PIC X(2).
           05  LEDC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDC-FILLER          PIC X(29).
