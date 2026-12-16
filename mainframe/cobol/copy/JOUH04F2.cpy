      * ==================================================================
      * COPYBOOK : JOUH04F2 - BALTIC HULL JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUH04F2.
           05  JOUH-REC-TYPE        PIC X(2).
           05  JOUH-JOURNAL-NO            PIC X(12).
           05  JOUH-HULL-REF              PIC X(10).
           05  JOUH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  JOUH-UPDATED-TS            PIC X(26).
           05  JOUH-CREATED-TS            PIC X(26).
           05  JOUH-CANCELLED-FLAG        PIC X.
           05  JOUH-EXPIRY-DATE           PIC 9(8).
           05  JOUH-EXPIRY-DATE-R REDEFINES JOUH-EXPIRY-DATE.
               10  JOUH-YYYY  PIC 9(4).
               10  JOUH-MM    PIC 99.
               10  JOUH-DD    PIC 99.
           05  JOUH-PORT-OF-DISCHARGE     PIC X(5).
           05  JOUH-CARGO-CLASS           PIC X(4).
           05  JOUH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUH-APPROVED-FLAG         PIC X.
           05  JOUH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  JOUH-FILLER          PIC X(30).
