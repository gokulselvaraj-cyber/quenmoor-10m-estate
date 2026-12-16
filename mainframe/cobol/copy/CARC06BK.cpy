      * ==================================================================
      * COPYBOOK : CARC06BK - AMER1CARGO CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARC06BK.
           05  CARC-REC-TYPE        PIC X(2).
           05  CARC-CARRIER-NO            PIC X(12).
           05  CARC-CARGO-REF             PIC X(10).
           05  CARC-PORT-OF-LOADING       PIC X(5).
           05  CARC-BROKER-REF            PIC X(14).
           05  CARC-SETTLEMENT-DATE       PIC 9(8).
           05  CARC-SETTLEMENT-DATE-R REDEFINES CARC-SETTLEMENT-DATE.
               10  CARC-YYYY  PIC 9(4).
               10  CARC-MM    PIC 99.
               10  CARC-DD    PIC 99.
           05  CARC-CREATED-BY            PIC X(12).
           05  CARC-PERIL-CODE            PIC X(4).
           05  CARC-SURVEYOR-REF          PIC X(12).
           05  CARC-CONTACT-EMAIL         PIC X(80).
           05  CARC-FILLER          PIC X(24).
