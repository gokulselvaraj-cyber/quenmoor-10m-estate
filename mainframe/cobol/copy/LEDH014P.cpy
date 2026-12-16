      * ==================================================================
      * COPYBOOK : LEDH014P - APAC HULL LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDH014P.
           05  LEDH-REC-TYPE        PIC X(2).
           05  LEDH-LEDGER-NO             PIC X(12).
           05  LEDH-HULL-REF              PIC X(16).
           05  LEDH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LEDH-LINE-COUNT            PIC S9(9) COMP.
           05  LEDH-SURVEYOR-REF          PIC X(12).
           05  LEDH-CONTACT-EMAIL         PIC X(80).
           05  LEDH-INSURED-NAME          PIC X(60).
           05  LEDH-CARGO-CLASS           PIC X(4).
           05  LEDH-EFFECTIVE-DATE        PIC 9(8).
           05  LEDH-EFFECTIVE-DATE-R REDEFINES LEDH-EFFECTIVE-DATE.
               10  LEDH-YYYY  PIC 9(4).
               10  LEDH-MM    PIC 99.
               10  LEDH-DD    PIC 99.
           05  LEDH-QUANTITY              PIC S9(9) COMP.
           05  LEDH-UPDATED-TS            PIC X(26).
           05  LEDH-PORT-OF-LOADING       PIC X(5).
           05  LEDH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LEDH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDH-FILLER          PIC X(17).
