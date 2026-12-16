      * ==================================================================
      * COPYBOOK : CLAH00CI - HULL CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAH00CI.
           05  CLAH-REC-TYPE        PIC X(2).
           05  CLAH-CLAUSE-NO             PIC X(12).
           05  CLAH-HULL-REF              PIC X(12).
           05  CLAH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAH-PORT-OF-LOADING       PIC X(5).
           05  CLAH-LIEN-FLAG             PIC X.
           05  CLAH-VESSEL-NAME           PIC X(40).
           05  CLAH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAH-CREATED-BY            PIC X(12).
           05  CLAH-UPDATED-TS            PIC X(26).
           05  CLAH-FILLER          PIC X(34).
