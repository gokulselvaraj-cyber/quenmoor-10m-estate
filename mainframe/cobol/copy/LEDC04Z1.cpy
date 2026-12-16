      * ==================================================================
      * COPYBOOK : LEDC04Z1 - LEVANT CARGO LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDC04Z1.
           05  LEDC-REC-TYPE        PIC X(2).
           05  LEDC-LEDGER-NO             PIC X(12).
           05  LEDC-CARGO-REF             PIC X(16).
           05  LEDC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LEDC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDC-PORT-OF-LOADING       PIC X(5).
           05  LEDC-STATUS-CODE           PIC X(3).
           05  LEDC-QUANTITY              PIC S9(9) COMP.
           05  LEDC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LEDC-EXPIRY-DATE           PIC 9(8).
           05  LEDC-EXPIRY-DATE-R REDEFINES LEDC-EXPIRY-DATE.
               10  LEDC-YYYY  PIC 9(4).
               10  LEDC-MM    PIC 99.
               10  LEDC-DD    PIC 99.
           05  LEDC-FILLER          PIC X(29).
