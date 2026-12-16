      * ==================================================================
      * COPYBOOK : DOCM02W0 - IBERIA MARINE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCM02W0.
           05  DOCM-REC-TYPE        PIC X(2).
           05  DOCM-DOCUMENT-NO           PIC X(12).
           05  DOCM-MARINE-REF            PIC X(12).
           05  DOCM-PERIL-CODE            PIC X(4).
           05  DOCM-INSURED-NAME          PIC X(60).
           05  DOCM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DOCM-VESSEL-NAME           PIC X(40).
           05  DOCM-UPDATED-TS            PIC X(26).
           05  DOCM-SURVEYOR-REF          PIC X(12).
           05  DOCM-EXPIRY-DATE           PIC 9(8).
           05  DOCM-EXPIRY-DATE-R REDEFINES DOCM-EXPIRY-DATE.
               10  DOCM-YYYY  PIC 9(4).
               10  DOCM-MM    PIC 99.
               10  DOCM-DD    PIC 99.
           05  DOCM-LIEN-FLAG             PIC X.
           05  DOCM-SETTLEMENT-DATE       PIC 9(8).
           05  DOCM-SETTLEMENT-DATE-R REDEFINES DOCM-SETTLEMENT-DATE.
               10  DOCM-YYYY  PIC 9(4).
               10  DOCM-MM    PIC 99.
               10  DOCM-DD    PIC 99.
           05  DOCM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DOCM-CURRENCY-CODE         PIC X(3).
           05  DOCM-CANCELLED-FLAG        PIC X.
           05  DOCM-FILLER          PIC X(16).
