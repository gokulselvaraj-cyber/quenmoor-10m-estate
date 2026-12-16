      * ==================================================================
      * COPYBOOK : LEDC0771 - NORDIC1CARGO LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDC0771.
           05  LEDC-REC-TYPE        PIC X(2).
           05  LEDC-LEDGER-NO             PIC X(12).
           05  LEDC-CARGO-REF             PIC X(10).
           05  LEDC-EFFECTIVE-DATE        PIC 9(8).
           05  LEDC-EFFECTIVE-DATE-R REDEFINES LEDC-EFFECTIVE-DATE.
               10  LEDC-YYYY  PIC 9(4).
               10  LEDC-MM    PIC 99.
               10  LEDC-DD    PIC 99.
           05  LEDC-LIEN-FLAG             PIC X.
           05  LEDC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LEDC-PRIORITY              PIC S9(9) COMP.
           05  LEDC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDC-UPDATED-TS            PIC X(26).
           05  LEDC-INSURED-NAME          PIC X(60).
           05  LEDC-TREATY-REF            PIC X(12).
           05  LEDC-FILLER          PIC X(29).
