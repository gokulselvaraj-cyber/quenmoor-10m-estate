      * ==================================================================
      * COPYBOOK : INSR02ZS - IBERIA REINSURANCE INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSR02ZS.
           05  INSR-REC-TYPE        PIC X(2).
           05  INSR-INSTALMENT-NO         PIC X(12).
           05  INSR-REINSURANCE-REF       PIC X(16).
           05  INSR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSR-APPROVED-FLAG         PIC X.
           05  INSR-EFFECTIVE-DATE        PIC 9(8).
           05  INSR-EFFECTIVE-DATE-R REDEFINES INSR-EFFECTIVE-DATE.
               10  INSR-YYYY  PIC 9(4).
               10  INSR-MM    PIC 99.
               10  INSR-DD    PIC 99.
           05  INSR-CURRENCY-CODE         PIC X(3).
           05  INSR-CANCELLED-FLAG        PIC X.
           05  INSR-UPDATED-TS            PIC X(26).
           05  INSR-PRIORITY              PIC S9(9) COMP.
           05  INSR-PERIL-CODE            PIC X(4).
           05  INSR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSR-PORT-OF-LOADING       PIC X(5).
           05  INSR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSR-FILLER          PIC X(32).
