      * ==================================================================
      * COPYBOOK : SETL05Q3 - APAC1LIABILITY SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETL05Q3.
           05  SETL-REC-TYPE        PIC X(2).
           05  SETL-SETTLEMENT-NO         PIC X(12).
           05  SETL-LIABILITY-REF         PIC X(16).
           05  SETL-PORT-OF-DISCHARGE     PIC X(5).
           05  SETL-CREATED-TS            PIC X(26).
           05  SETL-LIEN-FLAG             PIC X.
           05  SETL-VESSEL-NAME           PIC X(40).
           05  SETL-EXPIRY-DATE           PIC 9(8).
           05  SETL-EXPIRY-DATE-R REDEFINES SETL-EXPIRY-DATE.
               10  SETL-YYYY  PIC 9(4).
               10  SETL-MM    PIC 99.
               10  SETL-DD    PIC 99.
           05  SETL-PORT-OF-LOADING       PIC X(5).
           05  SETL-EFFECTIVE-DATE        PIC 9(8).
           05  SETL-EFFECTIVE-DATE-R REDEFINES SETL-EFFECTIVE-DATE.
               10  SETL-YYYY  PIC 9(4).
               10  SETL-MM    PIC 99.
               10  SETL-DD    PIC 99.
           05  SETL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETL-UPDATED-TS            PIC X(26).
           05  SETL-FILLER          PIC X(19).
