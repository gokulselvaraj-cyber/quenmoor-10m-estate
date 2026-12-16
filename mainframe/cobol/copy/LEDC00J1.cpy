      * ==================================================================
      * COPYBOOK : LEDC00J1 - CARGO LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDC00J1.
           05  LEDC-REC-TYPE        PIC X(2).
           05  LEDC-LEDGER-NO             PIC X(12).
           05  LEDC-CARGO-REF             PIC X(16).
           05  LEDC-REMARKS               PIC X(120).
           05  LEDC-CREATED-TS            PIC X(26).
           05  LEDC-PORT-OF-DISCHARGE     PIC X(5).
           05  LEDC-STATUS-CODE           PIC X(3).
           05  LEDC-LINE-COUNT            PIC S9(9) COMP.
           05  LEDC-CARGO-CLASS           PIC X(4).
           05  LEDC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LEDC-TREATY-REF            PIC X(12).
           05  LEDC-CONTACT-EMAIL         PIC X(80).
           05  LEDC-BROKER-REF            PIC X(14).
           05  LEDC-SETTLEMENT-DATE       PIC 9(8).
           05  LEDC-SETTLEMENT-DATE-R REDEFINES LEDC-SETTLEMENT-DATE.
               10  LEDC-YYYY  PIC 9(4).
               10  LEDC-MM    PIC 99.
               10  LEDC-DD    PIC 99.
           05  LEDC-FILLER          PIC X(29).
