      * ==================================================================
      * COPYBOOK : SHIB012M - EMEA BROKER SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIB012M.
           05  SHIB-REC-TYPE        PIC X(2).
           05  SHIB-SHIPMENT-NO           PIC X(12).
           05  SHIB-BROKER-REF            PIC X(10).
           05  SHIB-EXPIRY-DATE           PIC 9(8).
           05  SHIB-EXPIRY-DATE-R REDEFINES SHIB-EXPIRY-DATE.
               10  SHIB-YYYY  PIC 9(4).
               10  SHIB-MM    PIC 99.
               10  SHIB-DD    PIC 99.
           05  SHIB-CREATED-TS            PIC X(26).
           05  SHIB-INSURED-NAME          PIC X(60).
           05  SHIB-LINE-COUNT            PIC S9(9) COMP.
           05  SHIB-CARGO-CLASS           PIC X(4).
           05  SHIB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIB-COUNTRY-CODE          PIC X(2).
           05  SHIB-PRIORITY              PIC S9(9) COMP.
           05  SHIB-LIEN-FLAG             PIC X.
           05  SHIB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIB-PERIL-CODE            PIC X(4).
           05  SHIB-SURVEYOR-REF          PIC X(12).
           05  SHIB-FILLER          PIC X(38).
