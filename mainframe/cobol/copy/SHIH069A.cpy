      * ==================================================================
      * COPYBOOK : SHIH069A - AMER1HULL SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIH069A.
           05  SHIH-REC-TYPE        PIC X(2).
           05  SHIH-SHIPMENT-NO           PIC X(12).
           05  SHIH-HULL-REF              PIC X(12).
           05  SHIH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SHIH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SHIH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHIH-EFFECTIVE-DATE        PIC 9(8).
           05  SHIH-EFFECTIVE-DATE-R REDEFINES SHIH-EFFECTIVE-DATE.
               10  SHIH-YYYY  PIC 9(4).
               10  SHIH-MM    PIC 99.
               10  SHIH-DD    PIC 99.
           05  SHIH-REMARKS               PIC X(120).
           05  SHIH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SHIH-VESSEL-NAME           PIC X(40).
           05  SHIH-CANCELLED-FLAG        PIC X.
           05  SHIH-FILLER          PIC X(38).
