      * ==================================================================
      * COPYBOOK : RECC0078 - CARGO RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECC0078.
           05  RECC-REC-TYPE        PIC X(2).
           05  RECC-RECOVERY-NO           PIC X(12).
           05  RECC-CARGO-REF             PIC X(16).
           05  RECC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECC-EXPIRY-DATE           PIC 9(8).
           05  RECC-EXPIRY-DATE-R REDEFINES RECC-EXPIRY-DATE.
               10  RECC-YYYY  PIC 9(4).
               10  RECC-MM    PIC 99.
               10  RECC-DD    PIC 99.
           05  RECC-STATUS-CODE           PIC X(3).
           05  RECC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECC-EFFECTIVE-DATE        PIC 9(8).
           05  RECC-EFFECTIVE-DATE-R REDEFINES RECC-EFFECTIVE-DATE.
               10  RECC-YYYY  PIC 9(4).
               10  RECC-MM    PIC 99.
               10  RECC-DD    PIC 99.
           05  RECC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECC-CARGO-CLASS           PIC X(4).
           05  RECC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECC-SURVEYOR-REF          PIC X(12).
           05  RECC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECC-FILLER          PIC X(36).
