      * ==================================================================
      * COPYBOOK : SHIB06MM - AMER1BROKER SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIB06MM.
           05  SHIB-REC-TYPE        PIC X(2).
           05  SHIB-SHIPMENT-NO           PIC X(12).
           05  SHIB-BROKER-REF            PIC X(16).
           05  SHIB-PORT-OF-LOADING       PIC X(5).
           05  SHIB-EXPIRY-DATE           PIC 9(8).
           05  SHIB-EXPIRY-DATE-R REDEFINES SHIB-EXPIRY-DATE.
               10  SHIB-YYYY  PIC 9(4).
               10  SHIB-MM    PIC 99.
               10  SHIB-DD    PIC 99.
           05  SHIB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHIB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SHIB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHIB-SURVEYOR-REF          PIC X(12).
           05  SHIB-CANCELLED-FLAG        PIC X.
           05  SHIB-PORT-OF-DISCHARGE     PIC X(5).
           05  SHIB-FILLER          PIC X(38).
