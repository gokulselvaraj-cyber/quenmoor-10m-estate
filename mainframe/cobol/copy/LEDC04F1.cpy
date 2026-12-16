      * ==================================================================
      * COPYBOOK : LEDC04F1 - BALTIC CARGO LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDC04F1.
           05  LEDC-REC-TYPE        PIC X(2).
           05  LEDC-LEDGER-NO             PIC X(12).
           05  LEDC-CARGO-REF             PIC X(10).
           05  LEDC-REMARKS               PIC X(120).
           05  LEDC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDC-CREATED-BY            PIC X(12).
           05  LEDC-INSURED-NAME          PIC X(60).
           05  LEDC-CURRENCY-CODE         PIC X(3).
           05  LEDC-LINE-COUNT            PIC S9(9) COMP.
           05  LEDC-CARGO-CLASS           PIC X(4).
           05  LEDC-FILLER          PIC X(29).
