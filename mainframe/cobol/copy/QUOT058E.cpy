      * ==================================================================
      * COPYBOOK : QUOT058E - EMEA1TRANSIT QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOT058E.
           05  QUOT-REC-TYPE        PIC X(2).
           05  QUOT-QUOTE-NO              PIC X(12).
           05  QUOT-TRANSIT-REF           PIC X(16).
           05  QUOT-COUNTRY-CODE          PIC X(2).
           05  QUOT-PERIL-CODE            PIC X(4).
           05  QUOT-SURVEYOR-REF          PIC X(12).
           05  QUOT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  QUOT-REMARKS               PIC X(120).
           05  QUOT-CONTACT-EMAIL         PIC X(80).
           05  QUOT-VOYAGE-REF            PIC X(16).
           05  QUOT-EFFECTIVE-DATE        PIC 9(8).
           05  QUOT-EFFECTIVE-DATE-R REDEFINES QUOT-EFFECTIVE-DATE.
               10  QUOT-YYYY  PIC 9(4).
               10  QUOT-MM    PIC 99.
               10  QUOT-DD    PIC 99.
           05  QUOT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  QUOT-PORT-OF-LOADING       PIC X(5).
           05  QUOT-CREATED-TS            PIC X(26).
           05  QUOT-CANCELLED-FLAG        PIC X.
           05  QUOT-FILLER          PIC X(30).
