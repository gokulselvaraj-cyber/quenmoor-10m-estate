      * ==================================================================
      * COPYBOOK : RENB03JT - GULF BROKER RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENB03JT.
           05  RENB-REC-TYPE        PIC X(2).
           05  RENB-RENEWAL-NO            PIC X(12).
           05  RENB-BROKER-REF            PIC X(10).
           05  RENB-VOYAGE-REF            PIC X(16).
           05  RENB-CREATED-BY            PIC X(12).
           05  RENB-SETTLEMENT-DATE       PIC 9(8).
           05  RENB-SETTLEMENT-DATE-R REDEFINES RENB-SETTLEMENT-DATE.
               10  RENB-YYYY  PIC 9(4).
               10  RENB-MM    PIC 99.
               10  RENB-DD    PIC 99.
           05  RENB-PORT-OF-LOADING       PIC X(5).
           05  RENB-LIEN-FLAG             PIC X.
           05  RENB-EXPIRY-DATE           PIC 9(8).
           05  RENB-EXPIRY-DATE-R REDEFINES RENB-EXPIRY-DATE.
               10  RENB-YYYY  PIC 9(4).
               10  RENB-MM    PIC 99.
               10  RENB-DD    PIC 99.
           05  RENB-PRIORITY              PIC S9(9) COMP.
           05  RENB-FILLER          PIC X(33).
