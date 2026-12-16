      * ==================================================================
      * COPYBOOK : QUOH076E - NORDIC1HULL QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOH076E.
           05  QUOH-REC-TYPE        PIC X(2).
           05  QUOH-QUOTE-NO              PIC X(12).
           05  QUOH-HULL-REF              PIC X(10).
           05  QUOH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  QUOH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  QUOH-CONTACT-EMAIL         PIC X(80).
           05  QUOH-QUANTITY              PIC S9(9) COMP.
           05  QUOH-COUNTRY-CODE          PIC X(2).
           05  QUOH-LIEN-FLAG             PIC X.
           05  QUOH-CREATED-TS            PIC X(26).
           05  QUOH-REMARKS               PIC X(120).
           05  QUOH-TREATY-REF            PIC X(12).
           05  QUOH-VOYAGE-REF            PIC X(16).
           05  QUOH-FILLER          PIC X(30).
