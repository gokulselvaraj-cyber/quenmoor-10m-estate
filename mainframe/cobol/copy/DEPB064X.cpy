      * ==================================================================
      * COPYBOOK : DEPB064X - AMER1BROKER DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPB064X.
           05  DEPB-REC-TYPE        PIC X(2).
           05  DEPB-DEPOT-NO              PIC X(12).
           05  DEPB-BROKER-REF            PIC X(10).
           05  DEPB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEPB-PRIORITY              PIC S9(9) COMP.
           05  DEPB-LIEN-FLAG             PIC X.
           05  DEPB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEPB-EXPIRY-DATE           PIC 9(8).
           05  DEPB-EXPIRY-DATE-R REDEFINES DEPB-EXPIRY-DATE.
               10  DEPB-YYYY  PIC 9(4).
               10  DEPB-MM    PIC 99.
               10  DEPB-DD    PIC 99.
           05  DEPB-PERIL-CODE            PIC X(4).
           05  DEPB-CREATED-TS            PIC X(26).
           05  DEPB-PORT-OF-DISCHARGE     PIC X(5).
           05  DEPB-VESSEL-NAME           PIC X(40).
           05  DEPB-SURVEYOR-REF          PIC X(12).
           05  DEPB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPB-FILLER          PIC X(25).
