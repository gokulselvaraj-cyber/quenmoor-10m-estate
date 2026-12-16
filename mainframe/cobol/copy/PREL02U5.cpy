      * ==================================================================
      * COPYBOOK : PREL02U5 - IBERIA LIABILITY PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREL02U5.
           05  PREL-REC-TYPE        PIC X(2).
           05  PREL-PREMIUM-NO            PIC X(12).
           05  PREL-LIABILITY-REF         PIC X(16).
           05  PREL-EFFECTIVE-DATE        PIC 9(8).
           05  PREL-EFFECTIVE-DATE-R REDEFINES PREL-EFFECTIVE-DATE.
               10  PREL-YYYY  PIC 9(4).
               10  PREL-MM    PIC 99.
               10  PREL-DD    PIC 99.
           05  PREL-PRIORITY              PIC S9(9) COMP.
           05  PREL-APPROVED-FLAG         PIC X.
           05  PREL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PREL-LIEN-FLAG             PIC X.
           05  PREL-INSURED-NAME          PIC X(60).
           05  PREL-CURRENCY-CODE         PIC X(3).
           05  PREL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PREL-SETTLEMENT-DATE       PIC 9(8).
           05  PREL-SETTLEMENT-DATE-R REDEFINES PREL-SETTLEMENT-DATE.
               10  PREL-YYYY  PIC 9(4).
               10  PREL-MM    PIC 99.
               10  PREL-DD    PIC 99.
           05  PREL-FILLER          PIC X(21).
