      * ==================================================================
      * COPYBOOK : BORF03XX - BALTIC FLEET BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORF03XX.
           05  BORF-REC-TYPE        PIC X(2).
           05  BORF-BORDEREAU-NO          PIC X(12).
           05  BORF-FLEET-REF             PIC X(10).
           05  BORF-VOYAGE-REF            PIC X(16).
           05  BORF-VESSEL-NAME           PIC X(40).
           05  BORF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BORF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORF-QUANTITY              PIC S9(9) COMP.
           05  BORF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BORF-PERIL-CODE            PIC X(4).
           05  BORF-EFFECTIVE-DATE        PIC 9(8).
           05  BORF-EFFECTIVE-DATE-R REDEFINES BORF-EFFECTIVE-DATE.
               10  BORF-YYYY  PIC 9(4).
               10  BORF-MM    PIC 99.
               10  BORF-DD    PIC 99.
           05  BORF-LINE-COUNT            PIC S9(9) COMP.
           05  BORF-PORT-OF-LOADING       PIC X(5).
           05  BORF-CREATED-BY            PIC X(12).
           05  BORF-EXPIRY-DATE           PIC 9(8).
           05  BORF-EXPIRY-DATE-R REDEFINES BORF-EXPIRY-DATE.
               10  BORF-YYYY  PIC 9(4).
               10  BORF-MM    PIC 99.
               10  BORF-DD    PIC 99.
           05  BORF-FILLER          PIC X(37).
