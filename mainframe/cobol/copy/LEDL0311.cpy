      * ==================================================================
      * COPYBOOK : LEDL0311 - IBERIA LIABILITY LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDL0311.
           05  LEDL-REC-TYPE        PIC X(2).
           05  LEDL-LEDGER-NO             PIC X(12).
           05  LEDL-LIABILITY-REF         PIC X(16).
           05  LEDL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LEDL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDL-LINE-COUNT            PIC S9(9) COMP.
           05  LEDL-BROKER-REF            PIC X(14).
           05  LEDL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LEDL-TREATY-REF            PIC X(12).
           05  LEDL-CANCELLED-FLAG        PIC X.
           05  LEDL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LEDL-EFFECTIVE-DATE        PIC 9(8).
           05  LEDL-EFFECTIVE-DATE-R REDEFINES LEDL-EFFECTIVE-DATE.
               10  LEDL-YYYY  PIC 9(4).
               10  LEDL-MM    PIC 99.
               10  LEDL-DD    PIC 99.
           05  LEDL-APPROVED-FLAG         PIC X.
           05  LEDL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDL-FILLER          PIC X(29).
