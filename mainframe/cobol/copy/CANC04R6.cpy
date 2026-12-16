      * ==================================================================
      * COPYBOOK : CANC04R6 - LEVANT CARGO CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANC04R6.
           05  CANC-REC-TYPE        PIC X(2).
           05  CANC-CANCELLATION-NO       PIC X(12).
           05  CANC-CARGO-REF             PIC X(16).
           05  CANC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANC-PERIL-CODE            PIC X(4).
           05  CANC-CURRENCY-CODE         PIC X(3).
           05  CANC-TREATY-REF            PIC X(12).
           05  CANC-CONTACT-EMAIL         PIC X(80).
           05  CANC-PORT-OF-LOADING       PIC X(5).
           05  CANC-COUNTRY-CODE          PIC X(2).
           05  CANC-PRIORITY              PIC S9(9) COMP.
           05  CANC-FILLER          PIC X(34).
