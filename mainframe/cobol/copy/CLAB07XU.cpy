      * ==================================================================
      * COPYBOOK : CLAB07XU - GULF1BROKER CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAB07XU.
           05  CLAB-REC-TYPE        PIC X(2).
           05  CLAB-CLAUSE-NO             PIC X(12).
           05  CLAB-BROKER-REF            PIC X(16).
           05  CLAB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAB-PERIL-CODE            PIC X(4).
           05  CLAB-CARGO-CLASS           PIC X(4).
           05  CLAB-UPDATED-TS            PIC X(26).
           05  CLAB-EXPIRY-DATE           PIC 9(8).
           05  CLAB-EXPIRY-DATE-R REDEFINES CLAB-EXPIRY-DATE.
               10  CLAB-YYYY  PIC 9(4).
               10  CLAB-MM    PIC 99.
               10  CLAB-DD    PIC 99.
           05  CLAB-STATUS-CODE           PIC X(3).
           05  CLAB-PORT-OF-LOADING       PIC X(5).
           05  CLAB-APPROVED-FLAG         PIC X.
           05  CLAB-CANCELLED-FLAG        PIC X.
           05  CLAB-QUANTITY              PIC S9(9) COMP.
           05  CLAB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAB-VOYAGE-REF            PIC X(16).
           05  CLAB-FILLER          PIC X(34).
