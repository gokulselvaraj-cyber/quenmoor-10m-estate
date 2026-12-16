      * ==================================================================
      * COPYBOOK : RETC0808 - GULF1CARGO RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETC0808.
           05  RETC-REC-TYPE        PIC X(2).
           05  RETC-RETROCESSION-NO       PIC X(12).
           05  RETC-CARGO-REF             PIC X(12).
           05  RETC-EFFECTIVE-DATE        PIC 9(8).
           05  RETC-EFFECTIVE-DATE-R REDEFINES RETC-EFFECTIVE-DATE.
               10  RETC-YYYY  PIC 9(4).
               10  RETC-MM    PIC 99.
               10  RETC-DD    PIC 99.
           05  RETC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RETC-BROKER-REF            PIC X(14).
           05  RETC-PERIL-CODE            PIC X(4).
           05  RETC-UPDATED-TS            PIC X(26).
           05  RETC-LIEN-FLAG             PIC X.
           05  RETC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RETC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RETC-PORT-OF-LOADING       PIC X(5).
           05  RETC-APPROVED-FLAG         PIC X.
           05  RETC-FILLER          PIC X(24).
