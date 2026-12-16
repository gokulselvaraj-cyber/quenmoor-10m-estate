      * ==================================================================
      * COPYBOOK : ROUO01NC - APAC OFFSHORE ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUO01NC.
           05  ROUO-REC-TYPE        PIC X(2).
           05  ROUO-ROUTE-NO              PIC X(12).
           05  ROUO-OFFSHORE-REF          PIC X(12).
           05  ROUO-PORT-OF-DISCHARGE     PIC X(5).
           05  ROUO-BROKER-REF            PIC X(14).
           05  ROUO-COUNTRY-CODE          PIC X(2).
           05  ROUO-PERIL-CODE            PIC X(4).
           05  ROUO-PRIORITY              PIC S9(9) COMP.
           05  ROUO-CANCELLED-FLAG        PIC X.
           05  ROUO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ROUO-LINE-COUNT            PIC S9(9) COMP.
           05  ROUO-EXPIRY-DATE           PIC 9(8).
           05  ROUO-EXPIRY-DATE-R REDEFINES ROUO-EXPIRY-DATE.
               10  ROUO-YYYY  PIC 9(4).
               10  ROUO-MM    PIC 99.
               10  ROUO-DD    PIC 99.
           05  ROUO-CREATED-TS            PIC X(26).
           05  ROUO-SURVEYOR-REF          PIC X(12).
           05  ROUO-FILLER          PIC X(16).
