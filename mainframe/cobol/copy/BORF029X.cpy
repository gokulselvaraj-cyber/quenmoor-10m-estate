      * ==================================================================
      * COPYBOOK : BORF029X - NORDIC FLEET BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORF029X.
           05  BORF-REC-TYPE        PIC X(2).
           05  BORF-BORDEREAU-NO          PIC X(12).
           05  BORF-FLEET-REF             PIC X(10).
           05  BORF-APPROVED-FLAG         PIC X.
           05  BORF-QUANTITY              PIC S9(9) COMP.
           05  BORF-CREATED-TS            PIC X(26).
           05  BORF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BORF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORF-CANCELLED-FLAG        PIC X.
           05  BORF-CONTACT-EMAIL         PIC X(80).
           05  BORF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BORF-FILLER          PIC X(37).
