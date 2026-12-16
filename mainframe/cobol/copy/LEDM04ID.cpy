      * ==================================================================
      * COPYBOOK : LEDM04ID - LEVANT MARINE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDM04ID.
           05  LEDM-REC-TYPE        PIC X(2).
           05  LEDM-LEDGER-NO             PIC X(12).
           05  LEDM-MARINE-REF            PIC X(16).
           05  LEDM-EXPIRY-DATE           PIC 9(8).
           05  LEDM-EXPIRY-DATE-R REDEFINES LEDM-EXPIRY-DATE.
               10  LEDM-YYYY  PIC 9(4).
               10  LEDM-MM    PIC 99.
               10  LEDM-DD    PIC 99.
           05  LEDM-LINE-COUNT            PIC S9(9) COMP.
           05  LEDM-QUANTITY              PIC S9(9) COMP.
           05  LEDM-LIEN-FLAG             PIC X.
           05  LEDM-PRIORITY              PIC S9(9) COMP.
           05  LEDM-CARGO-CLASS           PIC X(4).
           05  LEDM-PORT-OF-DISCHARGE     PIC X(5).
           05  LEDM-CURRENCY-CODE         PIC X(3).
           05  LEDM-EFFECTIVE-DATE        PIC 9(8).
           05  LEDM-EFFECTIVE-DATE-R REDEFINES LEDM-EFFECTIVE-DATE.
               10  LEDM-YYYY  PIC 9(4).
               10  LEDM-MM    PIC 99.
               10  LEDM-DD    PIC 99.
           05  LEDM-BROKER-REF            PIC X(14).
           05  LEDM-CREATED-BY            PIC X(12).
           05  LEDM-FILLER          PIC X(29).
