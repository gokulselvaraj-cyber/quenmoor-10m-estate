      * ==================================================================
      * COPYBOOK : STAO054X - EMEA1OFFSHORE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAO054X.
           05  STAO-REC-TYPE        PIC X(2).
           05  STAO-STATEMENT-NO          PIC X(12).
           05  STAO-OFFSHORE-REF          PIC X(10).
           05  STAO-EXPIRY-DATE           PIC 9(8).
           05  STAO-EXPIRY-DATE-R REDEFINES STAO-EXPIRY-DATE.
               10  STAO-YYYY  PIC 9(4).
               10  STAO-MM    PIC 99.
               10  STAO-DD    PIC 99.
           05  STAO-PORT-OF-LOADING       PIC X(5).
           05  STAO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAO-VOYAGE-REF            PIC X(16).
           05  STAO-CREATED-TS            PIC X(26).
           05  STAO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAO-EFFECTIVE-DATE        PIC 9(8).
           05  STAO-EFFECTIVE-DATE-R REDEFINES STAO-EFFECTIVE-DATE.
               10  STAO-YYYY  PIC 9(4).
               10  STAO-MM    PIC 99.
               10  STAO-DD    PIC 99.
           05  STAO-UPDATED-TS            PIC X(26).
           05  STAO-FILLER          PIC X(25).
