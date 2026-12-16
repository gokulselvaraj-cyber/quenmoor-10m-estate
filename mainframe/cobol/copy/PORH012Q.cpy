      * ==================================================================
      * COPYBOOK : PORH012Q - EMEA HULL PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORH012Q.
           05  PORH-REC-TYPE        PIC X(2).
           05  PORH-PORT-NO               PIC X(12).
           05  PORH-HULL-REF              PIC X(10).
           05  PORH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PORH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PORH-LIEN-FLAG             PIC X.
           05  PORH-UPDATED-TS            PIC X(26).
           05  PORH-PORT-OF-LOADING       PIC X(5).
           05  PORH-INSURED-NAME          PIC X(60).
           05  PORH-CURRENCY-CODE         PIC X(3).
           05  PORH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PORH-COUNTRY-CODE          PIC X(2).
           05  PORH-CARGO-CLASS           PIC X(4).
           05  PORH-FILLER          PIC X(18).
