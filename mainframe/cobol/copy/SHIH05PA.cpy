      * ==================================================================
      * COPYBOOK : SHIH05PA - APAC1HULL SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIH05PA.
           05  SHIH-REC-TYPE        PIC X(2).
           05  SHIH-SHIPMENT-NO           PIC X(12).
           05  SHIH-HULL-REF              PIC X(16).
           05  SHIH-APPROVED-FLAG         PIC X.
           05  SHIH-EFFECTIVE-DATE        PIC 9(8).
           05  SHIH-EFFECTIVE-DATE-R REDEFINES SHIH-EFFECTIVE-DATE.
               10  SHIH-YYYY  PIC 9(4).
               10  SHIH-MM    PIC 99.
               10  SHIH-DD    PIC 99.
           05  SHIH-PORT-OF-DISCHARGE     PIC X(5).
           05  SHIH-CREATED-BY            PIC X(12).
           05  SHIH-SURVEYOR-REF          PIC X(12).
           05  SHIH-PERIL-CODE            PIC X(4).
           05  SHIH-SETTLEMENT-DATE       PIC 9(8).
           05  SHIH-SETTLEMENT-DATE-R REDEFINES SHIH-SETTLEMENT-DATE.
               10  SHIH-YYYY  PIC 9(4).
               10  SHIH-MM    PIC 99.
               10  SHIH-DD    PIC 99.
           05  SHIH-VOYAGE-REF            PIC X(16).
           05  SHIH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SHIH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SHIH-CONTACT-EMAIL         PIC X(80).
           05  SHIH-FILLER          PIC X(38).
