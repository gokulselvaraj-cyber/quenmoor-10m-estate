      * ==================================================================
      * COPYBOOK : SHII05SM - APAC1INLAND SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHII05SM.
           05  SHII-REC-TYPE        PIC X(2).
           05  SHII-SHIPMENT-NO           PIC X(12).
           05  SHII-INLAND-REF            PIC X(12).
           05  SHII-COUNTRY-CODE          PIC X(2).
           05  SHII-PORT-OF-DISCHARGE     PIC X(5).
           05  SHII-SETTLEMENT-DATE       PIC 9(8).
           05  SHII-SETTLEMENT-DATE-R REDEFINES SHII-SETTLEMENT-DATE.
               10  SHII-YYYY  PIC 9(4).
               10  SHII-MM    PIC 99.
               10  SHII-DD    PIC 99.
           05  SHII-PORT-OF-LOADING       PIC X(5).
           05  SHII-CANCELLED-FLAG        PIC X.
           05  SHII-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHII-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHII-PRIORITY              PIC S9(9) COMP.
           05  SHII-CURRENCY-CODE         PIC X(3).
           05  SHII-EFFECTIVE-DATE        PIC 9(8).
           05  SHII-EFFECTIVE-DATE-R REDEFINES SHII-EFFECTIVE-DATE.
               10  SHII-YYYY  PIC 9(4).
               10  SHII-MM    PIC 99.
               10  SHII-DD    PIC 99.
           05  SHII-CONTACT-EMAIL         PIC X(80).
           05  SHII-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHII-FILLER          PIC X(38).
