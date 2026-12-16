      * ==================================================================
      * COPYBOOK : RECB05M8 - APAC1BROKER RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECB05M8.
           05  RECB-REC-TYPE        PIC X(2).
           05  RECB-RECOVERY-NO           PIC X(12).
           05  RECB-BROKER-REF            PIC X(16).
           05  RECB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECB-PORT-OF-LOADING       PIC X(5).
           05  RECB-CREATED-TS            PIC X(26).
           05  RECB-SETTLEMENT-DATE       PIC 9(8).
           05  RECB-SETTLEMENT-DATE-R REDEFINES RECB-SETTLEMENT-DATE.
               10  RECB-YYYY  PIC 9(4).
               10  RECB-MM    PIC 99.
               10  RECB-DD    PIC 99.
           05  RECB-EFFECTIVE-DATE        PIC 9(8).
           05  RECB-EFFECTIVE-DATE-R REDEFINES RECB-EFFECTIVE-DATE.
               10  RECB-YYYY  PIC 9(4).
               10  RECB-MM    PIC 99.
               10  RECB-DD    PIC 99.
           05  RECB-PERIL-CODE            PIC X(4).
           05  RECB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECB-PRIORITY              PIC S9(9) COMP.
           05  RECB-EXPIRY-DATE           PIC 9(8).
           05  RECB-EXPIRY-DATE-R REDEFINES RECB-EXPIRY-DATE.
               10  RECB-YYYY  PIC 9(4).
               10  RECB-MM    PIC 99.
               10  RECB-DD    PIC 99.
           05  RECB-FILLER          PIC X(24).
