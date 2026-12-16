      * ==================================================================
      * COPYBOOK : COVH047U - BALTIC HULL COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVH047U.
           05  COVH-REC-TYPE        PIC X(2).
           05  COVH-COVERAGE-NO           PIC X(12).
           05  COVH-HULL-REF              PIC X(12).
           05  COVH-VOYAGE-REF            PIC X(16).
           05  COVH-SURVEYOR-REF          PIC X(12).
           05  COVH-INSURED-NAME          PIC X(60).
           05  COVH-STATUS-CODE           PIC X(3).
           05  COVH-TREATY-REF            PIC X(12).
           05  COVH-EXPIRY-DATE           PIC 9(8).
           05  COVH-EXPIRY-DATE-R REDEFINES COVH-EXPIRY-DATE.
               10  COVH-YYYY  PIC 9(4).
               10  COVH-MM    PIC 99.
               10  COVH-DD    PIC 99.
           05  COVH-PORT-OF-LOADING       PIC X(5).
           05  COVH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVH-FILLER          PIC X(34).
