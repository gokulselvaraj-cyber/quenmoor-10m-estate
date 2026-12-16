      * ==================================================================
      * COPYBOOK : INSH03T3 - GULF HULL INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSH03T3.
           05  INSH-REC-TYPE        PIC X(2).
           05  INSH-INSURED-NO            PIC X(12).
           05  INSH-HULL-REF              PIC X(12).
           05  INSH-VOYAGE-REF            PIC X(16).
           05  INSH-CREATED-TS            PIC X(26).
           05  INSH-INSURED-NAME          PIC X(60).
           05  INSH-PORT-OF-DISCHARGE     PIC X(5).
           05  INSH-CANCELLED-FLAG        PIC X.
           05  INSH-EXPIRY-DATE           PIC 9(8).
           05  INSH-EXPIRY-DATE-R REDEFINES INSH-EXPIRY-DATE.
               10  INSH-YYYY  PIC 9(4).
               10  INSH-MM    PIC 99.
               10  INSH-DD    PIC 99.
           05  INSH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSH-FILLER          PIC X(31).
