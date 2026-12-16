      * ==================================================================
      * COPYBOOK : LEDC0631 - APAC1CARGO LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDC0631.
           05  LEDC-REC-TYPE        PIC X(2).
           05  LEDC-LEDGER-NO             PIC X(12).
           05  LEDC-CARGO-REF             PIC X(16).
           05  LEDC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LEDC-LIEN-FLAG             PIC X.
           05  LEDC-VOYAGE-REF            PIC X(16).
           05  LEDC-VESSEL-NAME           PIC X(40).
           05  LEDC-QUANTITY              PIC S9(9) COMP.
           05  LEDC-CANCELLED-FLAG        PIC X.
           05  LEDC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDC-EFFECTIVE-DATE        PIC 9(8).
           05  LEDC-EFFECTIVE-DATE-R REDEFINES LEDC-EFFECTIVE-DATE.
               10  LEDC-YYYY  PIC 9(4).
               10  LEDC-MM    PIC 99.
               10  LEDC-DD    PIC 99.
           05  LEDC-TREATY-REF            PIC X(12).
           05  LEDC-FILLER          PIC X(29).
