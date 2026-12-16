      * ==================================================================
      * COPYBOOK : CONM06SO - NORDIC1MARINE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONM06SO.
           05  CONM-REC-TYPE        PIC X(2).
           05  CONM-CONDITION-NO          PIC X(12).
           05  CONM-MARINE-REF            PIC X(16).
           05  CONM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONM-PORT-OF-LOADING       PIC X(5).
           05  CONM-CARGO-CLASS           PIC X(4).
           05  CONM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONM-EFFECTIVE-DATE        PIC 9(8).
           05  CONM-EFFECTIVE-DATE-R REDEFINES CONM-EFFECTIVE-DATE.
               10  CONM-YYYY  PIC 9(4).
               10  CONM-MM    PIC 99.
               10  CONM-DD    PIC 99.
           05  CONM-BROKER-REF            PIC X(14).
           05  CONM-PERIL-CODE            PIC X(4).
           05  CONM-EXPIRY-DATE           PIC 9(8).
           05  CONM-EXPIRY-DATE-R REDEFINES CONM-EXPIRY-DATE.
               10  CONM-YYYY  PIC 9(4).
               10  CONM-MM    PIC 99.
               10  CONM-DD    PIC 99.
           05  CONM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONM-LIEN-FLAG             PIC X.
           05  CONM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONM-FILLER          PIC X(16).
