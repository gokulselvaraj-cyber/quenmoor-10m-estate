      * ==================================================================
      * COPYBOOK : LIMC04E2 - BALTIC CARGO LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMC04E2.
           05  LIMC-REC-TYPE        PIC X(2).
           05  LIMC-LIMIT-NO              PIC X(12).
           05  LIMC-CARGO-REF             PIC X(12).
           05  LIMC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIMC-APPROVED-FLAG         PIC X.
           05  LIMC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LIMC-LINE-COUNT            PIC S9(9) COMP.
           05  LIMC-CREATED-BY            PIC X(12).
           05  LIMC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMC-CREATED-TS            PIC X(26).
           05  LIMC-PORT-OF-LOADING       PIC X(5).
           05  LIMC-INSURED-NAME          PIC X(60).
           05  LIMC-COUNTRY-CODE          PIC X(2).
           05  LIMC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMC-FILLER          PIC X(18).
