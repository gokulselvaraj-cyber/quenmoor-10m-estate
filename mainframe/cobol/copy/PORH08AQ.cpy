      * ==================================================================
      * COPYBOOK : PORH08AQ - GULF1HULL PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORH08AQ.
           05  PORH-REC-TYPE        PIC X(2).
           05  PORH-PORT-NO               PIC X(12).
           05  PORH-HULL-REF              PIC X(12).
           05  PORH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PORH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PORH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PORH-COUNTRY-CODE          PIC X(2).
           05  PORH-PORT-OF-DISCHARGE     PIC X(5).
           05  PORH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORH-PORT-OF-LOADING       PIC X(5).
           05  PORH-STATUS-CODE           PIC X(3).
           05  PORH-FILLER          PIC X(18).
