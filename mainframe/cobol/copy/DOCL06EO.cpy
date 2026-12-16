      * ==================================================================
      * COPYBOOK : DOCL06EO - AMER1LIABILITY DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCL06EO.
           05  DOCL-REC-TYPE        PIC X(2).
           05  DOCL-DOCUMENT-NO           PIC X(12).
           05  DOCL-LIABILITY-REF         PIC X(12).
           05  DOCL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCL-CANCELLED-FLAG        PIC X.
           05  DOCL-CREATED-BY            PIC X(12).
           05  DOCL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DOCL-CREATED-TS            PIC X(26).
           05  DOCL-APPROVED-FLAG         PIC X.
           05  DOCL-COUNTRY-CODE          PIC X(2).
           05  DOCL-CONTACT-EMAIL         PIC X(80).
           05  DOCL-UPDATED-TS            PIC X(26).
           05  DOCL-PERIL-CODE            PIC X(4).
           05  DOCL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DOCL-FILLER          PIC X(16).
