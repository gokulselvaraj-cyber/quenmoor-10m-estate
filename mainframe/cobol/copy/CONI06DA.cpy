      * ==================================================================
      * COPYBOOK : CONI06DA - AMER1INLAND CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONI06DA.
           05  CONI-REC-TYPE        PIC X(2).
           05  CONI-CONTAINER-NO          PIC X(12).
           05  CONI-INLAND-REF            PIC X(10).
           05  CONI-EXPIRY-DATE           PIC 9(8).
           05  CONI-EXPIRY-DATE-R REDEFINES CONI-EXPIRY-DATE.
               10  CONI-YYYY  PIC 9(4).
               10  CONI-MM    PIC 99.
               10  CONI-DD    PIC 99.
           05  CONI-PORT-OF-DISCHARGE     PIC X(5).
           05  CONI-COUNTRY-CODE          PIC X(2).
           05  CONI-REMARKS               PIC X(120).
           05  CONI-UPDATED-TS            PIC X(26).
           05  CONI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONI-VESSEL-NAME           PIC X(40).
           05  CONI-LIEN-FLAG             PIC X.
           05  CONI-SURVEYOR-REF          PIC X(12).
           05  CONI-PORT-OF-LOADING       PIC X(5).
           05  CONI-FILLER          PIC X(38).
