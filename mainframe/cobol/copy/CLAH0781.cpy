      * ==================================================================
      * COPYBOOK : CLAH0781 - IBERIA1HULL CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAH0781.
           05  CLAH-REC-TYPE        PIC X(2).
           05  CLAH-CLAIM-NO              PIC X(12).
           05  CLAH-HULL-REF              PIC X(12).
           05  CLAH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAH-QUANTITY              PIC S9(9) COMP.
           05  CLAH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAH-PRIORITY              PIC S9(9) COMP.
           05  CLAH-CREATED-TS            PIC X(26).
           05  CLAH-CANCELLED-FLAG        PIC X.
           05  CLAH-APPROVED-FLAG         PIC X.
           05  CLAH-COUNTRY-CODE          PIC X(2).
           05  CLAH-VESSEL-NAME           PIC X(40).
           05  CLAH-FILLER          PIC X(17).
