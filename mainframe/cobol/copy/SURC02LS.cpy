      * ==================================================================
      * COPYBOOK : SURC02LS - NORDIC CARGO SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURC02LS.
           05  SURC-REC-TYPE        PIC X(2).
           05  SURC-SURVEYOR-NO           PIC X(12).
           05  SURC-CARGO-REF             PIC X(12).
           05  SURC-VOYAGE-REF            PIC X(16).
           05  SURC-SURVEYOR-REF          PIC X(12).
           05  SURC-BROKER-REF            PIC X(14).
           05  SURC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SURC-UPDATED-TS            PIC X(26).
           05  SURC-LINE-COUNT            PIC S9(9) COMP.
           05  SURC-QUANTITY              PIC S9(9) COMP.
           05  SURC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SURC-CREATED-BY            PIC X(12).
           05  SURC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SURC-FILLER          PIC X(32).
