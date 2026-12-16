      * ==================================================================
      * COPYBOOK : INCM05MP - APAC1MARINE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCM05MP.
           05  INCM-REC-TYPE        PIC X(2).
           05  INCM-INCIDENT-NO           PIC X(12).
           05  INCM-MARINE-REF            PIC X(16).
           05  INCM-CREATED-BY            PIC X(12).
           05  INCM-APPROVED-FLAG         PIC X.
           05  INCM-CONTACT-EMAIL         PIC X(80).
           05  INCM-INSURED-NAME          PIC X(60).
           05  INCM-CARGO-CLASS           PIC X(4).
           05  INCM-PERIL-CODE            PIC X(4).
           05  INCM-SETTLEMENT-DATE       PIC 9(8).
           05  INCM-SETTLEMENT-DATE-R REDEFINES INCM-SETTLEMENT-DATE.
               10  INCM-YYYY  PIC 9(4).
               10  INCM-MM    PIC 99.
               10  INCM-DD    PIC 99.
           05  INCM-LIEN-FLAG             PIC X.
           05  INCM-EXPIRY-DATE           PIC 9(8).
           05  INCM-EXPIRY-DATE-R REDEFINES INCM-EXPIRY-DATE.
               10  INCM-YYYY  PIC 9(4).
               10  INCM-MM    PIC 99.
               10  INCM-DD    PIC 99.
           05  INCM-CURRENCY-CODE         PIC X(3).
           05  INCM-VESSEL-NAME           PIC X(40).
           05  INCM-FILLER          PIC X(17).
