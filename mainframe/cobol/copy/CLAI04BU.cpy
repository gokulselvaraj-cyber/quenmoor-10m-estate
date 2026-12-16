      * ==================================================================
      * COPYBOOK : CLAI04BU - BALTIC INLAND CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAI04BU.
           05  CLAI-REC-TYPE        PIC X(2).
           05  CLAI-CLAUSE-NO             PIC X(12).
           05  CLAI-INLAND-REF            PIC X(12).
           05  CLAI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAI-CURRENCY-CODE         PIC X(3).
           05  CLAI-PERIL-CODE            PIC X(4).
           05  CLAI-CONTACT-EMAIL         PIC X(80).
           05  CLAI-EXPIRY-DATE           PIC 9(8).
           05  CLAI-EXPIRY-DATE-R REDEFINES CLAI-EXPIRY-DATE.
               10  CLAI-YYYY  PIC 9(4).
               10  CLAI-MM    PIC 99.
               10  CLAI-DD    PIC 99.
           05  CLAI-LINE-COUNT            PIC S9(9) COMP.
           05  CLAI-CREATED-TS            PIC X(26).
           05  CLAI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAI-PORT-OF-LOADING       PIC X(5).
           05  CLAI-TREATY-REF            PIC X(12).
           05  CLAI-FILLER          PIC X(34).
