      * ==================================================================
      * COPYBOOK : JOUH0272 - AMER HULL JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUH0272.
           05  JOUH-REC-TYPE        PIC X(2).
           05  JOUH-JOURNAL-NO            PIC X(12).
           05  JOUH-HULL-REF              PIC X(12).
           05  JOUH-PERIL-CODE            PIC X(4).
           05  JOUH-VESSEL-NAME           PIC X(40).
           05  JOUH-LIEN-FLAG             PIC X.
           05  JOUH-EFFECTIVE-DATE        PIC 9(8).
           05  JOUH-EFFECTIVE-DATE-R REDEFINES JOUH-EFFECTIVE-DATE.
               10  JOUH-YYYY  PIC 9(4).
               10  JOUH-MM    PIC 99.
               10  JOUH-DD    PIC 99.
           05  JOUH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  JOUH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUH-VOYAGE-REF            PIC X(16).
           05  JOUH-CURRENCY-CODE         PIC X(3).
           05  JOUH-INSURED-NAME          PIC X(60).
           05  JOUH-EXPIRY-DATE           PIC 9(8).
           05  JOUH-EXPIRY-DATE-R REDEFINES JOUH-EXPIRY-DATE.
               10  JOUH-YYYY  PIC 9(4).
               10  JOUH-MM    PIC 99.
               10  JOUH-DD    PIC 99.
           05  JOUH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  JOUH-CANCELLED-FLAG        PIC X.
           05  JOUH-FILLER          PIC X(30).
