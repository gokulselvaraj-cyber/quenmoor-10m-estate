      * ==================================================================
      * COPYBOOK : DOCM04K0 - LEVANT MARINE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCM04K0.
           05  DOCM-REC-TYPE        PIC X(2).
           05  DOCM-DOCUMENT-NO           PIC X(12).
           05  DOCM-MARINE-REF            PIC X(16).
           05  DOCM-CREATED-TS            PIC X(26).
           05  DOCM-CURRENCY-CODE         PIC X(3).
           05  DOCM-COUNTRY-CODE          PIC X(2).
           05  DOCM-SETTLEMENT-DATE       PIC 9(8).
           05  DOCM-SETTLEMENT-DATE-R REDEFINES DOCM-SETTLEMENT-DATE.
               10  DOCM-YYYY  PIC 9(4).
               10  DOCM-MM    PIC 99.
               10  DOCM-DD    PIC 99.
           05  DOCM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DOCM-CONTACT-EMAIL         PIC X(80).
           05  DOCM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DOCM-TREATY-REF            PIC X(12).
           05  DOCM-VESSEL-NAME           PIC X(40).
           05  DOCM-PORT-OF-LOADING       PIC X(5).
           05  DOCM-VOYAGE-REF            PIC X(16).
           05  DOCM-CANCELLED-FLAG        PIC X.
           05  DOCM-FILLER          PIC X(16).
