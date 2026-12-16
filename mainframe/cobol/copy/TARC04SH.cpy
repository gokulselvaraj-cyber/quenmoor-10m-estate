      * ==================================================================
      * COPYBOOK : TARC04SH - LEVANT CARGO TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARC04SH.
           05  TARC-REC-TYPE        PIC X(2).
           05  TARC-TARIFF-NO             PIC X(12).
           05  TARC-CARGO-REF             PIC X(10).
           05  TARC-PRIORITY              PIC S9(9) COMP.
           05  TARC-PERIL-CODE            PIC X(4).
           05  TARC-PORT-OF-LOADING       PIC X(5).
           05  TARC-REMARKS               PIC X(120).
           05  TARC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TARC-BROKER-REF            PIC X(14).
           05  TARC-APPROVED-FLAG         PIC X.
           05  TARC-LINE-COUNT            PIC S9(9) COMP.
           05  TARC-TREATY-REF            PIC X(12).
           05  TARC-COUNTRY-CODE          PIC X(2).
           05  TARC-FILLER          PIC X(33).
