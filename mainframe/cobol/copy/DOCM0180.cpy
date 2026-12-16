      * ==================================================================
      * COPYBOOK : DOCM0180 - APAC MARINE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCM0180.
           05  DOCM-REC-TYPE        PIC X(2).
           05  DOCM-DOCUMENT-NO           PIC X(12).
           05  DOCM-MARINE-REF            PIC X(16).
           05  DOCM-REMARKS               PIC X(120).
           05  DOCM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCM-EXPIRY-DATE           PIC 9(8).
           05  DOCM-EXPIRY-DATE-R REDEFINES DOCM-EXPIRY-DATE.
               10  DOCM-YYYY  PIC 9(4).
               10  DOCM-MM    PIC 99.
               10  DOCM-DD    PIC 99.
           05  DOCM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCM-CONTACT-EMAIL         PIC X(80).
           05  DOCM-APPROVED-FLAG         PIC X.
           05  DOCM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DOCM-CANCELLED-FLAG        PIC X.
           05  DOCM-CREATED-BY            PIC X(12).
           05  DOCM-FILLER          PIC X(16).
