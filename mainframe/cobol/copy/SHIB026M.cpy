      * ==================================================================
      * COPYBOOK : SHIB026M - AMER BROKER SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIB026M.
           05  SHIB-REC-TYPE        PIC X(2).
           05  SHIB-SHIPMENT-NO           PIC X(12).
           05  SHIB-BROKER-REF            PIC X(16).
           05  SHIB-CANCELLED-FLAG        PIC X.
           05  SHIB-CREATED-BY            PIC X(12).
           05  SHIB-REMARKS               PIC X(120).
           05  SHIB-LIEN-FLAG             PIC X.
           05  SHIB-EFFECTIVE-DATE        PIC 9(8).
           05  SHIB-EFFECTIVE-DATE-R REDEFINES SHIB-EFFECTIVE-DATE.
               10  SHIB-YYYY  PIC 9(4).
               10  SHIB-MM    PIC 99.
               10  SHIB-DD    PIC 99.
           05  SHIB-EXPIRY-DATE           PIC 9(8).
           05  SHIB-EXPIRY-DATE-R REDEFINES SHIB-EXPIRY-DATE.
               10  SHIB-YYYY  PIC 9(4).
               10  SHIB-MM    PIC 99.
               10  SHIB-DD    PIC 99.
           05  SHIB-SETTLEMENT-DATE       PIC 9(8).
           05  SHIB-SETTLEMENT-DATE-R REDEFINES SHIB-SETTLEMENT-DATE.
               10  SHIB-YYYY  PIC 9(4).
               10  SHIB-MM    PIC 99.
               10  SHIB-DD    PIC 99.
           05  SHIB-PERIL-CODE            PIC X(4).
           05  SHIB-CONTACT-EMAIL         PIC X(80).
           05  SHIB-TREATY-REF            PIC X(12).
           05  SHIB-FILLER          PIC X(38).
