      * ==================================================================
      * COPYBOOK : DOCB087O - GULF1BROKER DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCB087O.
           05  DOCB-REC-TYPE        PIC X(2).
           05  DOCB-DOCUMENT-NO           PIC X(12).
           05  DOCB-BROKER-REF            PIC X(10).
           05  DOCB-VOYAGE-REF            PIC X(16).
           05  DOCB-EFFECTIVE-DATE        PIC 9(8).
           05  DOCB-EFFECTIVE-DATE-R REDEFINES DOCB-EFFECTIVE-DATE.
               10  DOCB-YYYY  PIC 9(4).
               10  DOCB-MM    PIC 99.
               10  DOCB-DD    PIC 99.
           05  DOCB-CREATED-BY            PIC X(12).
           05  DOCB-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCB-PORT-OF-LOADING       PIC X(5).
           05  DOCB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DOCB-EXPIRY-DATE           PIC 9(8).
           05  DOCB-EXPIRY-DATE-R REDEFINES DOCB-EXPIRY-DATE.
               10  DOCB-YYYY  PIC 9(4).
               10  DOCB-MM    PIC 99.
               10  DOCB-DD    PIC 99.
           05  DOCB-CANCELLED-FLAG        PIC X.
           05  DOCB-CURRENCY-CODE         PIC X(3).
           05  DOCB-INSURED-NAME          PIC X(60).
           05  DOCB-FILLER          PIC X(28).
