      * ==================================================================
      * COPYBOOK : DOCM0680 - AMER1MARINE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCM0680.
           05  DOCM-REC-TYPE        PIC X(2).
           05  DOCM-DOCUMENT-NO           PIC X(12).
           05  DOCM-MARINE-REF            PIC X(16).
           05  DOCM-SURVEYOR-REF          PIC X(12).
           05  DOCM-APPROVED-FLAG         PIC X.
           05  DOCM-REMARKS               PIC X(120).
           05  DOCM-CARGO-CLASS           PIC X(4).
           05  DOCM-LIEN-FLAG             PIC X.
           05  DOCM-CREATED-TS            PIC X(26).
           05  DOCM-SETTLEMENT-DATE       PIC 9(8).
           05  DOCM-SETTLEMENT-DATE-R REDEFINES DOCM-SETTLEMENT-DATE.
               10  DOCM-YYYY  PIC 9(4).
               10  DOCM-MM    PIC 99.
               10  DOCM-DD    PIC 99.
           05  DOCM-STATUS-CODE           PIC X(3).
           05  DOCM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCM-PERIL-CODE            PIC X(4).
           05  DOCM-PORT-OF-LOADING       PIC X(5).
           05  DOCM-FILLER          PIC X(16).
