      * ==================================================================
      * COPYBOOK : QUOH04YE - LEVANT HULL QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOH04YE.
           05  QUOH-REC-TYPE        PIC X(2).
           05  QUOH-QUOTE-NO              PIC X(12).
           05  QUOH-HULL-REF              PIC X(16).
           05  QUOH-SURVEYOR-REF          PIC X(12).
           05  QUOH-VOYAGE-REF            PIC X(16).
           05  QUOH-COUNTRY-CODE          PIC X(2).
           05  QUOH-QUANTITY              PIC S9(9) COMP.
           05  QUOH-PORT-OF-LOADING       PIC X(5).
           05  QUOH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  QUOH-CREATED-BY            PIC X(12).
           05  QUOH-APPROVED-FLAG         PIC X.
           05  QUOH-FILLER          PIC X(30).
