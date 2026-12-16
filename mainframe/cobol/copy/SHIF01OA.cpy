      * ==================================================================
      * COPYBOOK : SHIF01OA - AMER FLEET SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIF01OA.
           05  SHIF-REC-TYPE        PIC X(2).
           05  SHIF-SHIPMENT-NO           PIC X(12).
           05  SHIF-FLEET-REF             PIC X(16).
           05  SHIF-LIEN-FLAG             PIC X.
           05  SHIF-EXPIRY-DATE           PIC 9(8).
           05  SHIF-EXPIRY-DATE-R REDEFINES SHIF-EXPIRY-DATE.
               10  SHIF-YYYY  PIC 9(4).
               10  SHIF-MM    PIC 99.
               10  SHIF-DD    PIC 99.
           05  SHIF-CURRENCY-CODE         PIC X(3).
           05  SHIF-SURVEYOR-REF          PIC X(12).
           05  SHIF-BROKER-REF            PIC X(14).
           05  SHIF-SETTLEMENT-DATE       PIC 9(8).
           05  SHIF-SETTLEMENT-DATE-R REDEFINES SHIF-SETTLEMENT-DATE.
               10  SHIF-YYYY  PIC 9(4).
               10  SHIF-MM    PIC 99.
               10  SHIF-DD    PIC 99.
           05  SHIF-PORT-OF-LOADING       PIC X(5).
           05  SHIF-FILLER          PIC X(26).
