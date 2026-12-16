      * ==================================================================
      * COPYBOOK : QUOH07QE - IBERIA1HULL QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOH07QE.
           05  QUOH-REC-TYPE        PIC X(2).
           05  QUOH-QUOTE-NO              PIC X(12).
           05  QUOH-HULL-REF              PIC X(12).
           05  QUOH-PERIL-CODE            PIC X(4).
           05  QUOH-STATUS-CODE           PIC X(3).
           05  QUOH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  QUOH-PRIORITY              PIC S9(9) COMP.
           05  QUOH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  QUOH-CREATED-BY            PIC X(12).
           05  QUOH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOH-CANCELLED-FLAG        PIC X.
           05  QUOH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  QUOH-PORT-OF-DISCHARGE     PIC X(5).
           05  QUOH-FILLER          PIC X(30).
