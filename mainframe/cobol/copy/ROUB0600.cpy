      * ==================================================================
      * COPYBOOK : ROUB0600 - APAC1BROKER ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUB0600.
           05  ROUB-REC-TYPE        PIC X(2).
           05  ROUB-ROUTE-NO              PIC X(12).
           05  ROUB-BROKER-REF            PIC X(12).
           05  ROUB-CANCELLED-FLAG        PIC X.
           05  ROUB-CREATED-TS            PIC X(26).
           05  ROUB-PORT-OF-LOADING       PIC X(5).
           05  ROUB-TREATY-REF            PIC X(12).
           05  ROUB-PORT-OF-DISCHARGE     PIC X(5).
           05  ROUB-CONTACT-EMAIL         PIC X(80).
           05  ROUB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ROUB-VESSEL-NAME           PIC X(40).
           05  ROUB-SETTLEMENT-DATE       PIC 9(8).
           05  ROUB-SETTLEMENT-DATE-R REDEFINES ROUB-SETTLEMENT-DATE.
               10  ROUB-YYYY  PIC 9(4).
               10  ROUB-MM    PIC 99.
               10  ROUB-DD    PIC 99.
           05  ROUB-EFFECTIVE-DATE        PIC 9(8).
           05  ROUB-EFFECTIVE-DATE-R REDEFINES ROUB-EFFECTIVE-DATE.
               10  ROUB-YYYY  PIC 9(4).
               10  ROUB-MM    PIC 99.
               10  ROUB-DD    PIC 99.
           05  ROUB-FILLER          PIC X(16).
