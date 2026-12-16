      * ==================================================================
      * COPYBOOK : CLAH02KI - NORDIC HULL CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAH02KI.
           05  CLAH-REC-TYPE        PIC X(2).
           05  CLAH-CLAUSE-NO             PIC X(12).
           05  CLAH-HULL-REF              PIC X(12).
           05  CLAH-CREATED-TS            PIC X(26).
           05  CLAH-VESSEL-NAME           PIC X(40).
           05  CLAH-LINE-COUNT            PIC S9(9) COMP.
           05  CLAH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAH-CANCELLED-FLAG        PIC X.
           05  CLAH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAH-PRIORITY              PIC S9(9) COMP.
           05  CLAH-FILLER          PIC X(34).
