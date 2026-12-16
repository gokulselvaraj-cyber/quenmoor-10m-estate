      * ==================================================================
      * COPYBOOK : INVH06KR - AMER1HULL INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVH06KR.
           05  INVH-REC-TYPE        PIC X(2).
           05  INVH-INVOICE-NO            PIC X(12).
           05  INVH-HULL-REF              PIC X(10).
           05  INVH-CANCELLED-FLAG        PIC X.
           05  INVH-APPROVED-FLAG         PIC X.
           05  INVH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVH-CREATED-BY            PIC X(12).
           05  INVH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVH-CONTACT-EMAIL         PIC X(80).
           05  INVH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INVH-REMARKS               PIC X(120).
           05  INVH-QUANTITY              PIC S9(9) COMP.
           05  INVH-PERIL-CODE            PIC X(4).
           05  INVH-FILLER          PIC X(19).
