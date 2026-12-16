      * ==================================================================
      * COPYBOOK : CERH017Z - APAC HULL CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERH017Z.
           05  CERH-REC-TYPE        PIC X(2).
           05  CERH-CERTIFICATE-NO        PIC X(12).
           05  CERH-HULL-REF              PIC X(16).
           05  CERH-QUANTITY              PIC S9(9) COMP.
           05  CERH-EFFECTIVE-DATE        PIC 9(8).
           05  CERH-EFFECTIVE-DATE-R REDEFINES CERH-EFFECTIVE-DATE.
               10  CERH-YYYY  PIC 9(4).
               10  CERH-MM    PIC 99.
               10  CERH-DD    PIC 99.
           05  CERH-APPROVED-FLAG         PIC X.
           05  CERH-CANCELLED-FLAG        PIC X.
           05  CERH-PORT-OF-DISCHARGE     PIC X(5).
           05  CERH-CURRENCY-CODE         PIC X(3).
           05  CERH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CERH-EXPIRY-DATE           PIC 9(8).
           05  CERH-EXPIRY-DATE-R REDEFINES CERH-EXPIRY-DATE.
               10  CERH-YYYY  PIC 9(4).
               10  CERH-MM    PIC 99.
               10  CERH-DD    PIC 99.
           05  CERH-INSURED-NAME          PIC X(60).
           05  CERH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CERH-SURVEYOR-REF          PIC X(12).
           05  CERH-FILLER          PIC X(39).
