      * ==================================================================
      * COPYBOOK : CONO02RO - NORDIC OFFSHORE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONO02RO.
           05  CONO-REC-TYPE        PIC X(2).
           05  CONO-CONDITION-NO          PIC X(12).
           05  CONO-OFFSHORE-REF          PIC X(16).
           05  CONO-CONTACT-EMAIL         PIC X(80).
           05  CONO-LIEN-FLAG             PIC X.
           05  CONO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONO-PERIL-CODE            PIC X(4).
           05  CONO-CREATED-TS            PIC X(26).
           05  CONO-COUNTRY-CODE          PIC X(2).
           05  CONO-UPDATED-TS            PIC X(26).
           05  CONO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONO-PORT-OF-LOADING       PIC X(5).
           05  CONO-PORT-OF-DISCHARGE     PIC X(5).
           05  CONO-STATUS-CODE           PIC X(3).
           05  CONO-INSURED-NAME          PIC X(60).
           05  CONO-FILLER          PIC X(28).
