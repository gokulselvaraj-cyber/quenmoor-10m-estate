      * ==================================================================
      * COPYBOOK : CERO014N - APAC OFFSHORE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERO014N.
           05  CERO-REC-TYPE        PIC X(2).
           05  CERO-CERTIFICATE-NO        PIC X(12).
           05  CERO-OFFSHORE-REF          PIC X(16).
           05  CERO-REMARKS               PIC X(120).
           05  CERO-SETTLEMENT-DATE       PIC 9(8).
           05  CERO-SETTLEMENT-DATE-R REDEFINES CERO-SETTLEMENT-DATE.
               10  CERO-YYYY  PIC 9(4).
               10  CERO-MM    PIC 99.
               10  CERO-DD    PIC 99.
           05  CERO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERO-CANCELLED-FLAG        PIC X.
           05  CERO-INSURED-NAME          PIC X(60).
           05  CERO-PORT-OF-DISCHARGE     PIC X(5).
           05  CERO-PRIORITY              PIC S9(9) COMP.
           05  CERO-PERIL-CODE            PIC X(4).
           05  CERO-CREATED-BY            PIC X(12).
           05  CERO-PORT-OF-LOADING       PIC X(5).
           05  CERO-CONTACT-EMAIL         PIC X(80).
           05  CERO-VOYAGE-REF            PIC X(16).
           05  CERO-FILLER          PIC X(39).
