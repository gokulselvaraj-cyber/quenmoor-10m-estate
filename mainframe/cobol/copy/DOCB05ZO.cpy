      * ==================================================================
      * COPYBOOK : DOCB05ZO - APAC1BROKER DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCB05ZO.
           05  DOCB-REC-TYPE        PIC X(2).
           05  DOCB-DOCUMENT-NO           PIC X(12).
           05  DOCB-BROKER-REF            PIC X(16).
           05  DOCB-INSURED-NAME          PIC X(60).
           05  DOCB-CONTACT-EMAIL         PIC X(80).
           05  DOCB-CURRENCY-CODE         PIC X(3).
           05  DOCB-VESSEL-NAME           PIC X(40).
           05  DOCB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DOCB-PORT-OF-LOADING       PIC X(5).
           05  DOCB-LIEN-FLAG             PIC X.
           05  DOCB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCB-SETTLEMENT-DATE       PIC 9(8).
           05  DOCB-SETTLEMENT-DATE-R REDEFINES DOCB-SETTLEMENT-DATE.
               10  DOCB-YYYY  PIC 9(4).
               10  DOCB-MM    PIC 99.
               10  DOCB-DD    PIC 99.
           05  DOCB-COUNTRY-CODE          PIC X(2).
           05  DOCB-VOYAGE-REF            PIC X(16).
           05  DOCB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DOCB-FILLER          PIC X(28).
