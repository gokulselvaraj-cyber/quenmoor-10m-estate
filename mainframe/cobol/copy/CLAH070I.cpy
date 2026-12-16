      * ==================================================================
      * COPYBOOK : CLAH070I - NORDIC1HULL CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAH070I.
           05  CLAH-REC-TYPE        PIC X(2).
           05  CLAH-CLAUSE-NO             PIC X(12).
           05  CLAH-HULL-REF              PIC X(12).
           05  CLAH-BROKER-REF            PIC X(14).
           05  CLAH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAH-TREATY-REF            PIC X(12).
           05  CLAH-CREATED-TS            PIC X(26).
           05  CLAH-INSURED-NAME          PIC X(60).
           05  CLAH-EXPIRY-DATE           PIC 9(8).
           05  CLAH-EXPIRY-DATE-R REDEFINES CLAH-EXPIRY-DATE.
               10  CLAH-YYYY  PIC 9(4).
               10  CLAH-MM    PIC 99.
               10  CLAH-DD    PIC 99.
           05  CLAH-PERIL-CODE            PIC X(4).
           05  CLAH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAH-EFFECTIVE-DATE        PIC 9(8).
           05  CLAH-EFFECTIVE-DATE-R REDEFINES CLAH-EFFECTIVE-DATE.
               10  CLAH-YYYY  PIC 9(4).
               10  CLAH-MM    PIC 99.
               10  CLAH-DD    PIC 99.
           05  CLAH-PRIORITY              PIC S9(9) COMP.
           05  CLAH-VOYAGE-REF            PIC X(16).
           05  CLAH-REMARKS               PIC X(120).
           05  CLAH-FILLER          PIC X(34).
