      * ==================================================================
      * COPYBOOK : RECC06V8 - NORDIC1CARGO RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECC06V8.
           05  RECC-REC-TYPE        PIC X(2).
           05  RECC-RECOVERY-NO           PIC X(12).
           05  RECC-CARGO-REF             PIC X(16).
           05  RECC-VESSEL-NAME           PIC X(40).
           05  RECC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECC-VOYAGE-REF            PIC X(16).
           05  RECC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECC-CREATED-TS            PIC X(26).
           05  RECC-INSURED-NAME          PIC X(60).
           05  RECC-QUANTITY              PIC S9(9) COMP.
           05  RECC-CARGO-CLASS           PIC X(4).
           05  RECC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECC-COUNTRY-CODE          PIC X(2).
           05  RECC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECC-FILLER          PIC X(36).
