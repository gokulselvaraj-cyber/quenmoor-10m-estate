      * ==================================================================
      * COPYBOOK : SHIO01PY - AMER OFFSHORE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIO01PY.
           05  SHIO-REC-TYPE        PIC X(2).
           05  SHIO-SHIPMENT-NO           PIC X(12).
           05  SHIO-OFFSHORE-REF          PIC X(12).
           05  SHIO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIO-CANCELLED-FLAG        PIC X.
           05  SHIO-APPROVED-FLAG         PIC X.
           05  SHIO-EFFECTIVE-DATE        PIC 9(8).
           05  SHIO-EFFECTIVE-DATE-R REDEFINES SHIO-EFFECTIVE-DATE.
               10  SHIO-YYYY  PIC 9(4).
               10  SHIO-MM    PIC 99.
               10  SHIO-DD    PIC 99.
           05  SHIO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHIO-PRIORITY              PIC S9(9) COMP.
           05  SHIO-REMARKS               PIC X(120).
           05  SHIO-VOYAGE-REF            PIC X(16).
           05  SHIO-INSURED-NAME          PIC X(60).
           05  SHIO-PORT-OF-DISCHARGE     PIC X(5).
           05  SHIO-CONTACT-EMAIL         PIC X(80).
           05  SHIO-EXPIRY-DATE           PIC 9(8).
           05  SHIO-EXPIRY-DATE-R REDEFINES SHIO-EXPIRY-DATE.
               10  SHIO-YYYY  PIC 9(4).
               10  SHIO-MM    PIC 99.
               10  SHIO-DD    PIC 99.
           05  SHIO-FILLER          PIC X(38).
