      * ==================================================================
      * COPYBOOK : STAR08BX - GULF1REINSURANCE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAR08BX.
           05  STAR-REC-TYPE        PIC X(2).
           05  STAR-STATEMENT-NO          PIC X(12).
           05  STAR-REINSURANCE-REF       PIC X(12).
           05  STAR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAR-EFFECTIVE-DATE        PIC 9(8).
           05  STAR-EFFECTIVE-DATE-R REDEFINES STAR-EFFECTIVE-DATE.
               10  STAR-YYYY  PIC 9(4).
               10  STAR-MM    PIC 99.
               10  STAR-DD    PIC 99.
           05  STAR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAR-CREATED-TS            PIC X(26).
           05  STAR-UPDATED-TS            PIC X(26).
           05  STAR-PORT-OF-LOADING       PIC X(5).
           05  STAR-CARGO-CLASS           PIC X(4).
           05  STAR-STATUS-CODE           PIC X(3).
           05  STAR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAR-PERIL-CODE            PIC X(4).
           05  STAR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  STAR-FILLER          PIC X(37).
