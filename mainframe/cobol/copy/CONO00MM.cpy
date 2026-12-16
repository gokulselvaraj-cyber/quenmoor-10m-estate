      * ==================================================================
      * COPYBOOK : CONO00MM - EMEA OFFSHORE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONO00MM.
           05  CONO-REC-TYPE        PIC X(2).
           05  CONO-CONTAINER-NO          PIC X(12).
           05  CONO-OFFSHORE-REF          PIC X(12).
           05  CONO-LIEN-FLAG             PIC X.
           05  CONO-SETTLEMENT-DATE       PIC 9(8).
           05  CONO-SETTLEMENT-DATE-R REDEFINES CONO-SETTLEMENT-DATE.
               10  CONO-YYYY  PIC 9(4).
               10  CONO-MM    PIC 99.
               10  CONO-DD    PIC 99.
           05  CONO-CONTACT-EMAIL         PIC X(80).
           05  CONO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONO-INSURED-NAME          PIC X(60).
           05  CONO-EXPIRY-DATE           PIC 9(8).
           05  CONO-EXPIRY-DATE-R REDEFINES CONO-EXPIRY-DATE.
               10  CONO-YYYY  PIC 9(4).
               10  CONO-MM    PIC 99.
               10  CONO-DD    PIC 99.
           05  CONO-PERIL-CODE            PIC X(4).
           05  CONO-UPDATED-TS            PIC X(26).
           05  CONO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONO-QUANTITY              PIC S9(9) COMP.
           05  CONO-BROKER-REF            PIC X(14).
           05  CONO-FILLER          PIC X(38).
