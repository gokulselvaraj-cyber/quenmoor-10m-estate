      * ==================================================================
      * COPYBOOK : ROUH07AO - IBERIA1HULL ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUH07AO.
           05  ROUH-REC-TYPE        PIC X(2).
           05  ROUH-ROUTE-NO              PIC X(12).
           05  ROUH-HULL-REF              PIC X(10).
           05  ROUH-PERIL-CODE            PIC X(4).
           05  ROUH-PORT-OF-DISCHARGE     PIC X(5).
           05  ROUH-INSURED-NAME          PIC X(60).
           05  ROUH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ROUH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ROUH-CARGO-CLASS           PIC X(4).
           05  ROUH-CREATED-TS            PIC X(26).
           05  ROUH-LIEN-FLAG             PIC X.
           05  ROUH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ROUH-FILLER          PIC X(16).
