      * ==================================================================
      * COPYBOOK : CONH06R0 - NORDIC1HULL CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONH06R0.
           05  CONH-REC-TYPE        PIC X(2).
           05  CONH-CONDITION-NO          PIC X(12).
           05  CONH-HULL-REF              PIC X(12).
           05  CONH-CREATED-TS            PIC X(26).
           05  CONH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONH-VOYAGE-REF            PIC X(16).
           05  CONH-CANCELLED-FLAG        PIC X.
           05  CONH-BROKER-REF            PIC X(14).
           05  CONH-SETTLEMENT-DATE       PIC 9(8).
           05  CONH-SETTLEMENT-DATE-R REDEFINES CONH-SETTLEMENT-DATE.
               10  CONH-YYYY  PIC 9(4).
               10  CONH-MM    PIC 99.
               10  CONH-DD    PIC 99.
           05  CONH-PERIL-CODE            PIC X(4).
           05  CONH-FILLER          PIC X(28).
