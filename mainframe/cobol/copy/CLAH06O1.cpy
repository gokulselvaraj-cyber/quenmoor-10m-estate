      * ==================================================================
      * COPYBOOK : CLAH06O1 - NORDIC1HULL CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAH06O1.
           05  CLAH-REC-TYPE        PIC X(2).
           05  CLAH-CLAIM-NO              PIC X(12).
           05  CLAH-HULL-REF              PIC X(12).
           05  CLAH-REMARKS               PIC X(120).
           05  CLAH-QUANTITY              PIC S9(9) COMP.
           05  CLAH-SURVEYOR-REF          PIC X(12).
           05  CLAH-TREATY-REF            PIC X(12).
           05  CLAH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAH-CREATED-BY            PIC X(12).
           05  CLAH-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAH-CREATED-TS            PIC X(26).
           05  CLAH-UPDATED-TS            PIC X(26).
           05  CLAH-STATUS-CODE           PIC X(3).
           05  CLAH-FILLER          PIC X(17).
