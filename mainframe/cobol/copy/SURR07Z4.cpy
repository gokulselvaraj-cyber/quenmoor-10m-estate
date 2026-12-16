      * ==================================================================
      * COPYBOOK : SURR07Z4 - GULF1REINSURANCE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURR07Z4.
           05  SURR-REC-TYPE        PIC X(2).
           05  SURR-SURVEYOR-NO           PIC X(12).
           05  SURR-REINSURANCE-REF       PIC X(10).
           05  SURR-EFFECTIVE-DATE        PIC 9(8).
           05  SURR-EFFECTIVE-DATE-R REDEFINES SURR-EFFECTIVE-DATE.
               10  SURR-YYYY  PIC 9(4).
               10  SURR-MM    PIC 99.
               10  SURR-DD    PIC 99.
           05  SURR-UPDATED-TS            PIC X(26).
           05  SURR-CURRENCY-CODE         PIC X(3).
           05  SURR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURR-STATUS-CODE           PIC X(3).
           05  SURR-QUANTITY              PIC S9(9) COMP.
           05  SURR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SURR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURR-FILLER          PIC X(32).
