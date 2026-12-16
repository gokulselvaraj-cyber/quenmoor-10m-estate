      * ==================================================================
      * COPYBOOK : TREP01J8 - APAC PROJECT TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREP01J8.
           05  TREP-REC-TYPE        PIC X(2).
           05  TREP-TREATY-NO             PIC X(12).
           05  TREP-PROJECT-REF           PIC X(16).
           05  TREP-CURRENCY-CODE         PIC X(3).
           05  TREP-PERIL-CODE            PIC X(4).
           05  TREP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREP-BROKER-REF            PIC X(14).
           05  TREP-COUNTRY-CODE          PIC X(2).
           05  TREP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TREP-TREATY-REF            PIC X(12).
           05  TREP-EXPIRY-DATE           PIC 9(8).
           05  TREP-EXPIRY-DATE-R REDEFINES TREP-EXPIRY-DATE.
               10  TREP-YYYY  PIC 9(4).
               10  TREP-MM    PIC 99.
               10  TREP-DD    PIC 99.
           05  TREP-CANCELLED-FLAG        PIC X.
           05  TREP-EFFECTIVE-DATE        PIC 9(8).
           05  TREP-EFFECTIVE-DATE-R REDEFINES TREP-EFFECTIVE-DATE.
               10  TREP-YYYY  PIC 9(4).
               10  TREP-MM    PIC 99.
               10  TREP-DD    PIC 99.
           05  TREP-LIEN-FLAG             PIC X.
           05  TREP-FILLER          PIC X(36).
