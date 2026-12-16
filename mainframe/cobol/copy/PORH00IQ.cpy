      * ==================================================================
      * COPYBOOK : PORH00IQ - HULL PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORH00IQ.
           05  PORH-REC-TYPE        PIC X(2).
           05  PORH-PORT-NO               PIC X(12).
           05  PORH-HULL-REF              PIC X(16).
           05  PORH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PORH-CURRENCY-CODE         PIC X(3).
           05  PORH-CARGO-CLASS           PIC X(4).
           05  PORH-PRIORITY              PIC S9(9) COMP.
           05  PORH-TREATY-REF            PIC X(12).
           05  PORH-REMARKS               PIC X(120).
           05  PORH-CREATED-TS            PIC X(26).
           05  PORH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PORH-PORT-OF-LOADING       PIC X(5).
           05  PORH-BROKER-REF            PIC X(14).
           05  PORH-INSURED-NAME          PIC X(60).
           05  PORH-FILLER          PIC X(18).
