      * ==================================================================
      * COPYBOOK : JOUH08B2 - GULF1HULL JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUH08B2.
           05  JOUH-REC-TYPE        PIC X(2).
           05  JOUH-JOURNAL-NO            PIC X(12).
           05  JOUH-HULL-REF              PIC X(10).
           05  JOUH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  JOUH-REMARKS               PIC X(120).
           05  JOUH-SURVEYOR-REF          PIC X(12).
           05  JOUH-LIEN-FLAG             PIC X.
           05  JOUH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  JOUH-QUANTITY              PIC S9(9) COMP.
           05  JOUH-CARGO-CLASS           PIC X(4).
           05  JOUH-CURRENCY-CODE         PIC X(3).
           05  JOUH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUH-FILLER          PIC X(30).
