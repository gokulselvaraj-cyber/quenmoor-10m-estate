      * ==================================================================
      * COPYBOOK : JOUR07IQ - IBERIA1REINSURANCE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUR07IQ.
           05  JOUR-REC-TYPE        PIC X(2).
           05  JOUR-JOURNAL-NO            PIC X(12).
           05  JOUR-REINSURANCE-REF       PIC X(10).
           05  JOUR-PRIORITY              PIC S9(9) COMP.
           05  JOUR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUR-PERIL-CODE            PIC X(4).
           05  JOUR-INSURED-NAME          PIC X(60).
           05  JOUR-PORT-OF-LOADING       PIC X(5).
           05  JOUR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUR-SETTLEMENT-DATE       PIC 9(8).
           05  JOUR-SETTLEMENT-DATE-R REDEFINES JOUR-SETTLEMENT-DATE.
               10  JOUR-YYYY  PIC 9(4).
               10  JOUR-MM    PIC 99.
               10  JOUR-DD    PIC 99.
           05  JOUR-TREATY-REF            PIC X(12).
           05  JOUR-FILLER          PIC X(18).
