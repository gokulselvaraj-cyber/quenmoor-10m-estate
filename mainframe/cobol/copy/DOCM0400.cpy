      * ==================================================================
      * COPYBOOK : DOCM0400 - BALTIC MARINE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCM0400.
           05  DOCM-REC-TYPE        PIC X(2).
           05  DOCM-DOCUMENT-NO           PIC X(12).
           05  DOCM-MARINE-REF            PIC X(16).
           05  DOCM-CURRENCY-CODE         PIC X(3).
           05  DOCM-CARGO-CLASS           PIC X(4).
           05  DOCM-EXPIRY-DATE           PIC 9(8).
           05  DOCM-EXPIRY-DATE-R REDEFINES DOCM-EXPIRY-DATE.
               10  DOCM-YYYY  PIC 9(4).
               10  DOCM-MM    PIC 99.
               10  DOCM-DD    PIC 99.
           05  DOCM-EFFECTIVE-DATE        PIC 9(8).
           05  DOCM-EFFECTIVE-DATE-R REDEFINES DOCM-EFFECTIVE-DATE.
               10  DOCM-YYYY  PIC 9(4).
               10  DOCM-MM    PIC 99.
               10  DOCM-DD    PIC 99.
           05  DOCM-PERIL-CODE            PIC X(4).
           05  DOCM-BROKER-REF            PIC X(14).
           05  DOCM-LINE-COUNT            PIC S9(9) COMP.
           05  DOCM-LIEN-FLAG             PIC X.
           05  DOCM-CREATED-BY            PIC X(12).
           05  DOCM-FILLER          PIC X(16).
