      * ==================================================================
      * COPYBOOK : SALC04LL - LEVANT CARGO SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALC04LL.
           05  SALC-REC-TYPE        PIC X(2).
           05  SALC-SALVAGE-NO            PIC X(12).
           05  SALC-CARGO-REF             PIC X(16).
           05  SALC-APPROVED-FLAG         PIC X.
           05  SALC-CANCELLED-FLAG        PIC X.
           05  SALC-CARGO-CLASS           PIC X(4).
           05  SALC-UPDATED-TS            PIC X(26).
           05  SALC-PORT-OF-DISCHARGE     PIC X(5).
           05  SALC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SALC-SETTLEMENT-DATE       PIC 9(8).
           05  SALC-SETTLEMENT-DATE-R REDEFINES SALC-SETTLEMENT-DATE.
               10  SALC-YYYY  PIC 9(4).
               10  SALC-MM    PIC 99.
               10  SALC-DD    PIC 99.
           05  SALC-FILLER          PIC X(25).
