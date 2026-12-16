      * ==================================================================
      * COPYBOOK : CLAF07FI - IBERIA1FLEET CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAF07FI.
           05  CLAF-REC-TYPE        PIC X(2).
           05  CLAF-CLAUSE-NO             PIC X(12).
           05  CLAF-FLEET-REF             PIC X(10).
           05  CLAF-UPDATED-TS            PIC X(26).
           05  CLAF-STATUS-CODE           PIC X(3).
           05  CLAF-TREATY-REF            PIC X(12).
           05  CLAF-EXPIRY-DATE           PIC 9(8).
           05  CLAF-EXPIRY-DATE-R REDEFINES CLAF-EXPIRY-DATE.
               10  CLAF-YYYY  PIC 9(4).
               10  CLAF-MM    PIC 99.
               10  CLAF-DD    PIC 99.
           05  CLAF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAF-CARGO-CLASS           PIC X(4).
           05  CLAF-PERIL-CODE            PIC X(4).
           05  CLAF-APPROVED-FLAG         PIC X.
           05  CLAF-FILLER          PIC X(22).
