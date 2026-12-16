      * ==================================================================
      * COPYBOOK : COVH06FU - AMER1HULL COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVH06FU.
           05  COVH-REC-TYPE        PIC X(2).
           05  COVH-COVERAGE-NO           PIC X(12).
           05  COVH-HULL-REF              PIC X(16).
           05  COVH-LINE-COUNT            PIC S9(9) COMP.
           05  COVH-PERIL-CODE            PIC X(4).
           05  COVH-LIEN-FLAG             PIC X.
           05  COVH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COVH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COVH-INSURED-NAME          PIC X(60).
           05  COVH-COUNTRY-CODE          PIC X(2).
           05  COVH-FILLER          PIC X(34).
