      * ==================================================================
      * COPYBOOK : CEST06PJ - NORDIC1TRANSIT CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CEST06PJ.
           05  CEST-REC-TYPE        PIC X(2).
           05  CEST-CESSION-NO            PIC X(12).
           05  CEST-TRANSIT-REF           PIC X(10).
           05  CEST-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CEST-PORT-OF-DISCHARGE     PIC X(5).
           05  CEST-PRIORITY              PIC S9(9) COMP.
           05  CEST-PERIL-CODE            PIC X(4).
           05  CEST-PORT-OF-LOADING       PIC X(5).
           05  CEST-TREATY-REF            PIC X(12).
           05  CEST-LIEN-FLAG             PIC X.
           05  CEST-EFFECTIVE-DATE        PIC 9(8).
           05  CEST-EFFECTIVE-DATE-R REDEFINES CEST-EFFECTIVE-DATE.
               10  CEST-YYYY  PIC 9(4).
               10  CEST-MM    PIC 99.
               10  CEST-DD    PIC 99.
           05  CEST-VESSEL-NAME           PIC X(40).
           05  CEST-CREATED-TS            PIC X(26).
           05  CEST-FILLER          PIC X(23).
