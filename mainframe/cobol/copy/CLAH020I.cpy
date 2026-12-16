      * ==================================================================
      * COPYBOOK : CLAH020I - AMER HULL CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAH020I.
           05  CLAH-REC-TYPE        PIC X(2).
           05  CLAH-CLAUSE-NO             PIC X(12).
           05  CLAH-HULL-REF              PIC X(10).
           05  CLAH-PORT-OF-LOADING       PIC X(5).
           05  CLAH-LINE-COUNT            PIC S9(9) COMP.
           05  CLAH-LIEN-FLAG             PIC X.
           05  CLAH-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAH-VESSEL-NAME           PIC X(40).
           05  CLAH-SETTLEMENT-DATE       PIC 9(8).
           05  CLAH-SETTLEMENT-DATE-R REDEFINES CLAH-SETTLEMENT-DATE.
               10  CLAH-YYYY  PIC 9(4).
               10  CLAH-MM    PIC 99.
               10  CLAH-DD    PIC 99.
           05  CLAH-CANCELLED-FLAG        PIC X.
           05  CLAH-EFFECTIVE-DATE        PIC 9(8).
           05  CLAH-EFFECTIVE-DATE-R REDEFINES CLAH-EFFECTIVE-DATE.
               10  CLAH-YYYY  PIC 9(4).
               10  CLAH-MM    PIC 99.
               10  CLAH-DD    PIC 99.
           05  CLAH-UPDATED-TS            PIC X(26).
           05  CLAH-FILLER          PIC X(34).
