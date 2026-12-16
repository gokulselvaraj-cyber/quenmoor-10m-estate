      * ==================================================================
      * COPYBOOK : PORM078E - IBERIA1MARINE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORM078E.
           05  PORM-REC-TYPE        PIC X(2).
           05  PORM-PORT-NO               PIC X(12).
           05  PORM-MARINE-REF            PIC X(16).
           05  PORM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PORM-PERIL-CODE            PIC X(4).
           05  PORM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PORM-EXPIRY-DATE           PIC 9(8).
           05  PORM-EXPIRY-DATE-R REDEFINES PORM-EXPIRY-DATE.
               10  PORM-YYYY  PIC 9(4).
               10  PORM-MM    PIC 99.
               10  PORM-DD    PIC 99.
           05  PORM-REMARKS               PIC X(120).
           05  PORM-CANCELLED-FLAG        PIC X.
           05  PORM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PORM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PORM-SURVEYOR-REF          PIC X(12).
           05  PORM-LIEN-FLAG             PIC X.
           05  PORM-FILLER          PIC X(30).
