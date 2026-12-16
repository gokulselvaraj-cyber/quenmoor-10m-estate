      * ==================================================================
      * COPYBOOK : QUOM05K2 - APAC1MARINE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOM05K2.
           05  QUOM-REC-TYPE        PIC X(2).
           05  QUOM-QUOTE-NO              PIC X(12).
           05  QUOM-MARINE-REF            PIC X(12).
           05  QUOM-PERIL-CODE            PIC X(4).
           05  QUOM-INSURED-NAME          PIC X(60).
           05  QUOM-CURRENCY-CODE         PIC X(3).
           05  QUOM-PORT-OF-LOADING       PIC X(5).
           05  QUOM-TREATY-REF            PIC X(12).
           05  QUOM-EXPIRY-DATE           PIC 9(8).
           05  QUOM-EXPIRY-DATE-R REDEFINES QUOM-EXPIRY-DATE.
               10  QUOM-YYYY  PIC 9(4).
               10  QUOM-MM    PIC 99.
               10  QUOM-DD    PIC 99.
           05  QUOM-VOYAGE-REF            PIC X(16).
           05  QUOM-FILLER          PIC X(18).
