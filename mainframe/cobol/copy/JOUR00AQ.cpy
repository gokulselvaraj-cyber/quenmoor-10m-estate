      * ==================================================================
      * COPYBOOK : JOUR00AQ - REINSURANCE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUR00AQ.
           05  JOUR-REC-TYPE        PIC X(2).
           05  JOUR-JOURNAL-NO            PIC X(12).
           05  JOUR-REINSURANCE-REF       PIC X(16).
           05  JOUR-UPDATED-TS            PIC X(26).
           05  JOUR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  JOUR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  JOUR-TREATY-REF            PIC X(12).
           05  JOUR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  JOUR-EFFECTIVE-DATE        PIC 9(8).
           05  JOUR-EFFECTIVE-DATE-R REDEFINES JOUR-EFFECTIVE-DATE.
               10  JOUR-YYYY  PIC 9(4).
               10  JOUR-MM    PIC 99.
               10  JOUR-DD    PIC 99.
           05  JOUR-INSURED-NAME          PIC X(60).
           05  JOUR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUR-FILLER          PIC X(18).
