      * ==================================================================
      * COPYBOOK : INSC06IG - AMER1CARGO INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSC06IG.
           05  INSC-REC-TYPE        PIC X(2).
           05  INSC-INSTALMENT-NO         PIC X(12).
           05  INSC-CARGO-REF             PIC X(16).
           05  INSC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSC-CONTACT-EMAIL         PIC X(80).
           05  INSC-LINE-COUNT            PIC S9(9) COMP.
           05  INSC-REMARKS               PIC X(120).
           05  INSC-CURRENCY-CODE         PIC X(3).
           05  INSC-EFFECTIVE-DATE        PIC 9(8).
           05  INSC-EFFECTIVE-DATE-R REDEFINES INSC-EFFECTIVE-DATE.
               10  INSC-YYYY  PIC 9(4).
               10  INSC-MM    PIC 99.
               10  INSC-DD    PIC 99.
           05  INSC-PORT-OF-DISCHARGE     PIC X(5).
           05  INSC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSC-BROKER-REF            PIC X(14).
           05  INSC-FILLER          PIC X(32).
