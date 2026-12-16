      * ==================================================================
      * COPYBOOK : PREI02P5 - NORDIC INLAND PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREI02P5.
           05  PREI-REC-TYPE        PIC X(2).
           05  PREI-PREMIUM-NO            PIC X(12).
           05  PREI-INLAND-REF            PIC X(16).
           05  PREI-COUNTRY-CODE          PIC X(2).
           05  PREI-CREATED-TS            PIC X(26).
           05  PREI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PREI-APPROVED-FLAG         PIC X.
           05  PREI-PERIL-CODE            PIC X(4).
           05  PREI-PORT-OF-DISCHARGE     PIC X(5).
           05  PREI-BROKER-REF            PIC X(14).
           05  PREI-QUANTITY              PIC S9(9) COMP.
           05  PREI-LIEN-FLAG             PIC X.
           05  PREI-INSURED-NAME          PIC X(60).
           05  PREI-FILLER          PIC X(33).
