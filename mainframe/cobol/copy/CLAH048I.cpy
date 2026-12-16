      * ==================================================================
      * COPYBOOK : CLAH048I - BALTIC HULL CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAH048I.
           05  CLAH-REC-TYPE        PIC X(2).
           05  CLAH-CLAUSE-NO             PIC X(12).
           05  CLAH-HULL-REF              PIC X(10).
           05  CLAH-CREATED-TS            PIC X(26).
           05  CLAH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAH-TREATY-REF            PIC X(12).
           05  CLAH-SURVEYOR-REF          PIC X(12).
           05  CLAH-VOYAGE-REF            PIC X(16).
           05  CLAH-CANCELLED-FLAG        PIC X.
           05  CLAH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAH-FILLER          PIC X(34).
