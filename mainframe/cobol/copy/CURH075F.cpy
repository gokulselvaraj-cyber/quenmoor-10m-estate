      * ==================================================================
      * COPYBOOK : CURH075F - NORDIC1HULL CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURH075F.
           05  CURH-REC-TYPE        PIC X(2).
           05  CURH-CURRENCY-NO           PIC X(12).
           05  CURH-HULL-REF              PIC X(10).
           05  CURH-INSURED-NAME          PIC X(60).
           05  CURH-UPDATED-TS            PIC X(26).
           05  CURH-CONTACT-EMAIL         PIC X(80).
           05  CURH-EXPIRY-DATE           PIC 9(8).
           05  CURH-EXPIRY-DATE-R REDEFINES CURH-EXPIRY-DATE.
               10  CURH-YYYY  PIC 9(4).
               10  CURH-MM    PIC 99.
               10  CURH-DD    PIC 99.
           05  CURH-BROKER-REF            PIC X(14).
           05  CURH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CURH-PERIL-CODE            PIC X(4).
           05  CURH-FILLER          PIC X(19).
