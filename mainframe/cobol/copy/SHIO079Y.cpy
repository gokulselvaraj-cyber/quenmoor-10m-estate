      * ==================================================================
      * COPYBOOK : SHIO079Y - IBERIA1OFFSHORE SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIO079Y.
           05  SHIO-REC-TYPE        PIC X(2).
           05  SHIO-SHIPMENT-NO           PIC X(12).
           05  SHIO-OFFSHORE-REF          PIC X(12).
           05  SHIO-UPDATED-TS            PIC X(26).
           05  SHIO-LINE-COUNT            PIC S9(9) COMP.
           05  SHIO-PERIL-CODE            PIC X(4).
           05  SHIO-EFFECTIVE-DATE        PIC 9(8).
           05  SHIO-EFFECTIVE-DATE-R REDEFINES SHIO-EFFECTIVE-DATE.
               10  SHIO-YYYY  PIC 9(4).
               10  SHIO-MM    PIC 99.
               10  SHIO-DD    PIC 99.
           05  SHIO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SHIO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHIO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SHIO-PORT-OF-DISCHARGE     PIC X(5).
           05  SHIO-INSURED-NAME          PIC X(60).
           05  SHIO-BROKER-REF            PIC X(14).
           05  SHIO-SURVEYOR-REF          PIC X(12).
           05  SHIO-FILLER          PIC X(38).
