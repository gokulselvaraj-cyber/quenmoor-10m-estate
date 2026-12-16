      * ==================================================================
      * COPYBOOK : SHIF050A - EMEA1FLEET SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIF050A.
           05  SHIF-REC-TYPE        PIC X(2).
           05  SHIF-SHIPMENT-NO           PIC X(12).
           05  SHIF-FLEET-REF             PIC X(10).
           05  SHIF-PERIL-CODE            PIC X(4).
           05  SHIF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHIF-SETTLEMENT-DATE       PIC 9(8).
           05  SHIF-SETTLEMENT-DATE-R REDEFINES SHIF-SETTLEMENT-DATE.
               10  SHIF-YYYY  PIC 9(4).
               10  SHIF-MM    PIC 99.
               10  SHIF-DD    PIC 99.
           05  SHIF-REMARKS               PIC X(120).
           05  SHIF-LIEN-FLAG             PIC X.
           05  SHIF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHIF-EXPIRY-DATE           PIC 9(8).
           05  SHIF-EXPIRY-DATE-R REDEFINES SHIF-EXPIRY-DATE.
               10  SHIF-YYYY  PIC 9(4).
               10  SHIF-MM    PIC 99.
               10  SHIF-DD    PIC 99.
           05  SHIF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SHIF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIF-EFFECTIVE-DATE        PIC 9(8).
           05  SHIF-EFFECTIVE-DATE-R REDEFINES SHIF-EFFECTIVE-DATE.
               10  SHIF-YYYY  PIC 9(4).
               10  SHIF-MM    PIC 99.
               10  SHIF-DD    PIC 99.
           05  SHIF-FILLER          PIC X(26).
