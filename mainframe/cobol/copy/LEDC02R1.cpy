      * ==================================================================
      * COPYBOOK : LEDC02R1 - NORDIC CARGO LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDC02R1.
           05  LEDC-REC-TYPE        PIC X(2).
           05  LEDC-LEDGER-NO             PIC X(12).
           05  LEDC-CARGO-REF             PIC X(10).
           05  LEDC-UPDATED-TS            PIC X(26).
           05  LEDC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LEDC-INSURED-NAME          PIC X(60).
           05  LEDC-CURRENCY-CODE         PIC X(3).
           05  LEDC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDC-CARGO-CLASS           PIC X(4).
           05  LEDC-TREATY-REF            PIC X(12).
           05  LEDC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDC-LINE-COUNT            PIC S9(9) COMP.
           05  LEDC-FILLER          PIC X(29).
