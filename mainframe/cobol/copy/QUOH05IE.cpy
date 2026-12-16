      * ==================================================================
      * COPYBOOK : QUOH05IE - EMEA1HULL QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOH05IE.
           05  QUOH-REC-TYPE        PIC X(2).
           05  QUOH-QUOTE-NO              PIC X(12).
           05  QUOH-HULL-REF              PIC X(16).
           05  QUOH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOH-CREATED-TS            PIC X(26).
           05  QUOH-COUNTRY-CODE          PIC X(2).
           05  QUOH-CANCELLED-FLAG        PIC X.
           05  QUOH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  QUOH-TREATY-REF            PIC X(12).
           05  QUOH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  QUOH-FILLER          PIC X(30).
