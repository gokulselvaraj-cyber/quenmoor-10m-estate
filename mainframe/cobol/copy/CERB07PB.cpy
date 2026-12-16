      * ==================================================================
      * COPYBOOK : CERB07PB - IBERIA1BROKER CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERB07PB.
           05  CERB-REC-TYPE        PIC X(2).
           05  CERB-CERTIFICATE-NO        PIC X(12).
           05  CERB-BROKER-REF            PIC X(10).
           05  CERB-CANCELLED-FLAG        PIC X.
           05  CERB-CREATED-BY            PIC X(12).
           05  CERB-CURRENCY-CODE         PIC X(3).
           05  CERB-VOYAGE-REF            PIC X(16).
           05  CERB-COUNTRY-CODE          PIC X(2).
           05  CERB-CREATED-TS            PIC X(26).
           05  CERB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CERB-PRIORITY              PIC S9(9) COMP.
           05  CERB-EXPIRY-DATE           PIC 9(8).
           05  CERB-EXPIRY-DATE-R REDEFINES CERB-EXPIRY-DATE.
               10  CERB-YYYY  PIC 9(4).
               10  CERB-MM    PIC 99.
               10  CERB-DD    PIC 99.
           05  CERB-PORT-OF-DISCHARGE     PIC X(5).
           05  CERB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CERB-FILLER          PIC X(39).
