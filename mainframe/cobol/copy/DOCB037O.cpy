      * ==================================================================
      * COPYBOOK : DOCB037O - IBERIA BROKER DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCB037O.
           05  DOCB-REC-TYPE        PIC X(2).
           05  DOCB-DOCUMENT-NO           PIC X(12).
           05  DOCB-BROKER-REF            PIC X(10).
           05  DOCB-EXPIRY-DATE           PIC 9(8).
           05  DOCB-EXPIRY-DATE-R REDEFINES DOCB-EXPIRY-DATE.
               10  DOCB-YYYY  PIC 9(4).
               10  DOCB-MM    PIC 99.
               10  DOCB-DD    PIC 99.
           05  DOCB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DOCB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCB-EFFECTIVE-DATE        PIC 9(8).
           05  DOCB-EFFECTIVE-DATE-R REDEFINES DOCB-EFFECTIVE-DATE.
               10  DOCB-YYYY  PIC 9(4).
               10  DOCB-MM    PIC 99.
               10  DOCB-DD    PIC 99.
           05  DOCB-VESSEL-NAME           PIC X(40).
           05  DOCB-LIEN-FLAG             PIC X.
           05  DOCB-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCB-UPDATED-TS            PIC X(26).
           05  DOCB-COUNTRY-CODE          PIC X(2).
           05  DOCB-REMARKS               PIC X(120).
           05  DOCB-PERIL-CODE            PIC X(4).
           05  DOCB-FILLER          PIC X(28).
