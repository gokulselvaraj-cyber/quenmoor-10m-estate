      * ==================================================================
      * COPYBOOK : LEDC0131 - EMEA CARGO LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDC0131.
           05  LEDC-REC-TYPE        PIC X(2).
           05  LEDC-LEDGER-NO             PIC X(12).
           05  LEDC-CARGO-REF             PIC X(12).
           05  LEDC-PERIL-CODE            PIC X(4).
           05  LEDC-SURVEYOR-REF          PIC X(12).
           05  LEDC-PORT-OF-LOADING       PIC X(5).
           05  LEDC-SETTLEMENT-DATE       PIC 9(8).
           05  LEDC-SETTLEMENT-DATE-R REDEFINES LEDC-SETTLEMENT-DATE.
               10  LEDC-YYYY  PIC 9(4).
               10  LEDC-MM    PIC 99.
               10  LEDC-DD    PIC 99.
           05  LEDC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDC-TREATY-REF            PIC X(12).
           05  LEDC-CARGO-CLASS           PIC X(4).
           05  LEDC-UPDATED-TS            PIC X(26).
           05  LEDC-FILLER          PIC X(29).
