      * ==================================================================
      * COPYBOOK : CURH061F - APAC1HULL CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURH061F.
           05  CURH-REC-TYPE        PIC X(2).
           05  CURH-CURRENCY-NO           PIC X(12).
           05  CURH-HULL-REF              PIC X(16).
           05  CURH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CURH-PRIORITY              PIC S9(9) COMP.
           05  CURH-CREATED-BY            PIC X(12).
           05  CURH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURH-PORT-OF-LOADING       PIC X(5).
           05  CURH-CANCELLED-FLAG        PIC X.
           05  CURH-FILLER          PIC X(19).
