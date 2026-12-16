      * ==================================================================
      * COPYBOOK : CLAH084I - GULF1HULL CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAH084I.
           05  CLAH-REC-TYPE        PIC X(2).
           05  CLAH-CLAUSE-NO             PIC X(12).
           05  CLAH-HULL-REF              PIC X(12).
           05  CLAH-CANCELLED-FLAG        PIC X.
           05  CLAH-STATUS-CODE           PIC X(3).
           05  CLAH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAH-BROKER-REF            PIC X(14).
           05  CLAH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAH-LIEN-FLAG             PIC X.
           05  CLAH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAH-UPDATED-TS            PIC X(26).
           05  CLAH-FILLER          PIC X(34).
