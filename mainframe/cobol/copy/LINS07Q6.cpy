      * ==================================================================
      * COPYBOOK : LINS07Q6 - IBERIA1STORAGE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINS07Q6.
           05  LINS-REC-TYPE        PIC X(2).
           05  LINS-LINESLIP-NO           PIC X(12).
           05  LINS-STORAGE-REF           PIC X(16).
           05  LINS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LINS-PERIL-CODE            PIC X(4).
           05  LINS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINS-TREATY-REF            PIC X(12).
           05  LINS-COUNTRY-CODE          PIC X(2).
           05  LINS-INSURED-NAME          PIC X(60).
           05  LINS-SETTLEMENT-DATE       PIC 9(8).
           05  LINS-SETTLEMENT-DATE-R REDEFINES LINS-SETTLEMENT-DATE.
               10  LINS-YYYY  PIC 9(4).
               10  LINS-MM    PIC 99.
               10  LINS-DD    PIC 99.
           05  LINS-APPROVED-FLAG         PIC X.
           05  LINS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LINS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINS-EFFECTIVE-DATE        PIC 9(8).
           05  LINS-EFFECTIVE-DATE-R REDEFINES LINS-EFFECTIVE-DATE.
               10  LINS-YYYY  PIC 9(4).
               10  LINS-MM    PIC 99.
               10  LINS-DD    PIC 99.
           05  LINS-CANCELLED-FLAG        PIC X.
           05  LINS-FILLER          PIC X(22).
