      * ==================================================================
      * COPYBOOK : EXCC08BP - GULF1CARGO EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCC08BP.
           05  EXCC-REC-TYPE        PIC X(2).
           05  EXCC-EXCLUSION-NO          PIC X(12).
           05  EXCC-CARGO-REF             PIC X(16).
           05  EXCC-LINE-COUNT            PIC S9(9) COMP.
           05  EXCC-SURVEYOR-REF          PIC X(12).
           05  EXCC-APPROVED-FLAG         PIC X.
           05  EXCC-COUNTRY-CODE          PIC X(2).
           05  EXCC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCC-CREATED-TS            PIC X(26).
           05  EXCC-PRIORITY              PIC S9(9) COMP.
           05  EXCC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCC-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCC-CURRENCY-CODE         PIC X(3).
           05  EXCC-CONTACT-EMAIL         PIC X(80).
           05  EXCC-FILLER          PIC X(29).
