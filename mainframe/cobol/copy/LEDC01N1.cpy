      * ==================================================================
      * COPYBOOK : LEDC01N1 - APAC CARGO LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDC01N1.
           05  LEDC-REC-TYPE        PIC X(2).
           05  LEDC-LEDGER-NO             PIC X(12).
           05  LEDC-CARGO-REF             PIC X(12).
           05  LEDC-SURVEYOR-REF          PIC X(12).
           05  LEDC-EFFECTIVE-DATE        PIC 9(8).
           05  LEDC-EFFECTIVE-DATE-R REDEFINES LEDC-EFFECTIVE-DATE.
               10  LEDC-YYYY  PIC 9(4).
               10  LEDC-MM    PIC 99.
               10  LEDC-DD    PIC 99.
           05  LEDC-BROKER-REF            PIC X(14).
           05  LEDC-PORT-OF-DISCHARGE     PIC X(5).
           05  LEDC-TREATY-REF            PIC X(12).
           05  LEDC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LEDC-PRIORITY              PIC S9(9) COMP.
           05  LEDC-PORT-OF-LOADING       PIC X(5).
           05  LEDC-FILLER          PIC X(29).
