      * ==================================================================
      * COPYBOOK : POLT06FO - AMER1TRANSIT POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLT06FO.
           05  POLT-REC-TYPE        PIC X(2).
           05  POLT-POLICY-NO             PIC X(12).
           05  POLT-TRANSIT-REF           PIC X(12).
           05  POLT-COUNTRY-CODE          PIC X(2).
           05  POLT-CANCELLED-FLAG        PIC X.
           05  POLT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  POLT-CREATED-BY            PIC X(12).
           05  POLT-EXPIRY-DATE           PIC 9(8).
           05  POLT-EXPIRY-DATE-R REDEFINES POLT-EXPIRY-DATE.
               10  POLT-YYYY  PIC 9(4).
               10  POLT-MM    PIC 99.
               10  POLT-DD    PIC 99.
           05  POLT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLT-UPDATED-TS            PIC X(26).
           05  POLT-CONTACT-EMAIL         PIC X(80).
           05  POLT-SETTLEMENT-DATE       PIC 9(8).
           05  POLT-SETTLEMENT-DATE-R REDEFINES POLT-SETTLEMENT-DATE.
               10  POLT-YYYY  PIC 9(4).
               10  POLT-MM    PIC 99.
               10  POLT-DD    PIC 99.
           05  POLT-PORT-OF-LOADING       PIC X(5).
           05  POLT-PERIL-CODE            PIC X(4).
           05  POLT-FILLER          PIC X(28).
