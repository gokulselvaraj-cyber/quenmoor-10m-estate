      * ==================================================================
      * COPYBOOK : SHII00SM - EMEA INLAND SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHII00SM.
           05  SHII-REC-TYPE        PIC X(2).
           05  SHII-SHIPMENT-NO           PIC X(12).
           05  SHII-INLAND-REF            PIC X(10).
           05  SHII-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHII-VESSEL-NAME           PIC X(40).
           05  SHII-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SHII-TREATY-REF            PIC X(12).
           05  SHII-EFFECTIVE-DATE        PIC 9(8).
           05  SHII-EFFECTIVE-DATE-R REDEFINES SHII-EFFECTIVE-DATE.
               10  SHII-YYYY  PIC 9(4).
               10  SHII-MM    PIC 99.
               10  SHII-DD    PIC 99.
           05  SHII-BROKER-REF            PIC X(14).
           05  SHII-PERIL-CODE            PIC X(4).
           05  SHII-INSURED-NAME          PIC X(60).
           05  SHII-UPDATED-TS            PIC X(26).
           05  SHII-PORT-OF-DISCHARGE     PIC X(5).
           05  SHII-FILLER          PIC X(38).
