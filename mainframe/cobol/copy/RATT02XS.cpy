      * ==================================================================
      * COPYBOOK : RATT02XS - IBERIA TRANSIT RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATT02XS.
           05  RATT-REC-TYPE        PIC X(2).
           05  RATT-RATE-NO               PIC X(12).
           05  RATT-TRANSIT-REF           PIC X(12).
           05  RATT-PORT-OF-DISCHARGE     PIC X(5).
           05  RATT-CANCELLED-FLAG        PIC X.
           05  RATT-COUNTRY-CODE          PIC X(2).
           05  RATT-EXPIRY-DATE           PIC 9(8).
           05  RATT-EXPIRY-DATE-R REDEFINES RATT-EXPIRY-DATE.
               10  RATT-YYYY  PIC 9(4).
               10  RATT-MM    PIC 99.
               10  RATT-DD    PIC 99.
           05  RATT-VOYAGE-REF            PIC X(16).
           05  RATT-CURRENCY-CODE         PIC X(3).
           05  RATT-TREATY-REF            PIC X(12).
           05  RATT-CONTACT-EMAIL         PIC X(80).
           05  RATT-PERIL-CODE            PIC X(4).
           05  RATT-REMARKS               PIC X(120).
           05  RATT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RATT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATT-FILLER          PIC X(32).
