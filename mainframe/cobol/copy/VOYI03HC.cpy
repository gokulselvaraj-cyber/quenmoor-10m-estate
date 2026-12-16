      * ==================================================================
      * COPYBOOK : VOYI03HC - GULF INLAND VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYI03HC.
           05  VOYI-REC-TYPE        PIC X(2).
           05  VOYI-VOYAGE-NO             PIC X(12).
           05  VOYI-INLAND-REF            PIC X(16).
           05  VOYI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VOYI-VOYAGE-REF            PIC X(16).
           05  VOYI-REMARKS               PIC X(120).
           05  VOYI-EXPIRY-DATE           PIC 9(8).
           05  VOYI-EXPIRY-DATE-R REDEFINES VOYI-EXPIRY-DATE.
               10  VOYI-YYYY  PIC 9(4).
               10  VOYI-MM    PIC 99.
               10  VOYI-DD    PIC 99.
           05  VOYI-LIEN-FLAG             PIC X.
           05  VOYI-EFFECTIVE-DATE        PIC 9(8).
           05  VOYI-EFFECTIVE-DATE-R REDEFINES VOYI-EFFECTIVE-DATE.
               10  VOYI-YYYY  PIC 9(4).
               10  VOYI-MM    PIC 99.
               10  VOYI-DD    PIC 99.
           05  VOYI-STATUS-CODE           PIC X(3).
           05  VOYI-FILLER          PIC X(16).
