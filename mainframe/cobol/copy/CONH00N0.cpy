      * ==================================================================
      * COPYBOOK : CONH00N0 - EMEA HULL CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONH00N0.
           05  CONH-REC-TYPE        PIC X(2).
           05  CONH-CONDITION-NO          PIC X(12).
           05  CONH-HULL-REF              PIC X(12).
           05  CONH-BROKER-REF            PIC X(14).
           05  CONH-PERIL-CODE            PIC X(4).
           05  CONH-PORT-OF-DISCHARGE     PIC X(5).
           05  CONH-STATUS-CODE           PIC X(3).
           05  CONH-CREATED-BY            PIC X(12).
           05  CONH-VOYAGE-REF            PIC X(16).
           05  CONH-EXPIRY-DATE           PIC 9(8).
           05  CONH-EXPIRY-DATE-R REDEFINES CONH-EXPIRY-DATE.
               10  CONH-YYYY  PIC 9(4).
               10  CONH-MM    PIC 99.
               10  CONH-DD    PIC 99.
           05  CONH-FILLER          PIC X(28).
