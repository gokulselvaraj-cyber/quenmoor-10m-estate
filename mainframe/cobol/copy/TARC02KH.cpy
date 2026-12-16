      * ==================================================================
      * COPYBOOK : TARC02KH - NORDIC CARGO TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARC02KH.
           05  TARC-REC-TYPE        PIC X(2).
           05  TARC-TARIFF-NO             PIC X(12).
           05  TARC-CARGO-REF             PIC X(10).
           05  TARC-VOYAGE-REF            PIC X(16).
           05  TARC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARC-CURRENCY-CODE         PIC X(3).
           05  TARC-LIEN-FLAG             PIC X.
           05  TARC-QUANTITY              PIC S9(9) COMP.
           05  TARC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TARC-VESSEL-NAME           PIC X(40).
           05  TARC-SURVEYOR-REF          PIC X(12).
           05  TARC-FILLER          PIC X(33).
