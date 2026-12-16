      * ==================================================================
      * COPYBOOK : STAR013X - EMEA REINSURANCE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAR013X.
           05  STAR-REC-TYPE        PIC X(2).
           05  STAR-STATEMENT-NO          PIC X(12).
           05  STAR-REINSURANCE-REF       PIC X(16).
           05  STAR-PRIORITY              PIC S9(9) COMP.
           05  STAR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAR-CREATED-TS            PIC X(26).
           05  STAR-EXPIRY-DATE           PIC 9(8).
           05  STAR-EXPIRY-DATE-R REDEFINES STAR-EXPIRY-DATE.
               10  STAR-YYYY  PIC 9(4).
               10  STAR-MM    PIC 99.
               10  STAR-DD    PIC 99.
           05  STAR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAR-CREATED-BY            PIC X(12).
           05  STAR-LINE-COUNT            PIC S9(9) COMP.
           05  STAR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  STAR-CARGO-CLASS           PIC X(4).
           05  STAR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  STAR-FILLER          PIC X(37).
