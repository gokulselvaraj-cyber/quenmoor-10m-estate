      * ==================================================================
      * COPYBOOK : PORH07QQ - IBERIA1HULL PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORH07QQ.
           05  PORH-REC-TYPE        PIC X(2).
           05  PORH-PORT-NO               PIC X(12).
           05  PORH-HULL-REF              PIC X(12).
           05  PORH-APPROVED-FLAG         PIC X.
           05  PORH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PORH-BROKER-REF            PIC X(14).
           05  PORH-CREATED-TS            PIC X(26).
           05  PORH-LIEN-FLAG             PIC X.
           05  PORH-CANCELLED-FLAG        PIC X.
           05  PORH-INSURED-NAME          PIC X(60).
           05  PORH-QUANTITY              PIC S9(9) COMP.
           05  PORH-UPDATED-TS            PIC X(26).
           05  PORH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORH-PORT-OF-LOADING       PIC X(5).
           05  PORH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORH-FILLER          PIC X(18).
