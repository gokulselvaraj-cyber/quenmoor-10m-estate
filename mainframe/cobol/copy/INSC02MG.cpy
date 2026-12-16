      * ==================================================================
      * COPYBOOK : INSC02MG - NORDIC CARGO INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSC02MG.
           05  INSC-REC-TYPE        PIC X(2).
           05  INSC-INSTALMENT-NO         PIC X(12).
           05  INSC-CARGO-REF             PIC X(16).
           05  INSC-PERIL-CODE            PIC X(4).
           05  INSC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSC-PORT-OF-DISCHARGE     PIC X(5).
           05  INSC-CARGO-CLASS           PIC X(4).
           05  INSC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSC-COUNTRY-CODE          PIC X(2).
           05  INSC-SURVEYOR-REF          PIC X(12).
           05  INSC-FILLER          PIC X(32).
