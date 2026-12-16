      * ==================================================================
      * COPYBOOK : VOYC03CC - GULF CARGO VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYC03CC.
           05  VOYC-REC-TYPE        PIC X(2).
           05  VOYC-VOYAGE-NO             PIC X(12).
           05  VOYC-CARGO-REF             PIC X(12).
           05  VOYC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VOYC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYC-REMARKS               PIC X(120).
           05  VOYC-PRIORITY              PIC S9(9) COMP.
           05  VOYC-SURVEYOR-REF          PIC X(12).
           05  VOYC-PORT-OF-DISCHARGE     PIC X(5).
           05  VOYC-CREATED-TS            PIC X(26).
           05  VOYC-LINE-COUNT            PIC S9(9) COMP.
           05  VOYC-EXPIRY-DATE           PIC 9(8).
           05  VOYC-EXPIRY-DATE-R REDEFINES VOYC-EXPIRY-DATE.
               10  VOYC-YYYY  PIC 9(4).
               10  VOYC-MM    PIC 99.
               10  VOYC-DD    PIC 99.
           05  VOYC-CREATED-BY            PIC X(12).
           05  VOYC-FILLER          PIC X(28).
