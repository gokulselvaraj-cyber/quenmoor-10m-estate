      * ==================================================================
      * COPYBOOK : CLAH06GI - AMER1HULL CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAH06GI.
           05  CLAH-REC-TYPE        PIC X(2).
           05  CLAH-CLAUSE-NO             PIC X(12).
           05  CLAH-HULL-REF              PIC X(12).
           05  CLAH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAH-STATUS-CODE           PIC X(3).
           05  CLAH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAH-EFFECTIVE-DATE        PIC 9(8).
           05  CLAH-EFFECTIVE-DATE-R REDEFINES CLAH-EFFECTIVE-DATE.
               10  CLAH-YYYY  PIC 9(4).
               10  CLAH-MM    PIC 99.
               10  CLAH-DD    PIC 99.
           05  CLAH-TREATY-REF            PIC X(12).
           05  CLAH-PORT-OF-LOADING       PIC X(5).
           05  CLAH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAH-VESSEL-NAME           PIC X(40).
           05  CLAH-CONTACT-EMAIL         PIC X(80).
           05  CLAH-CREATED-TS            PIC X(26).
           05  CLAH-CURRENCY-CODE         PIC X(3).
           05  CLAH-FILLER          PIC X(34).
