      * ==================================================================
      * COPYBOOK : CARB052K - EMEA1BROKER CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARB052K.
           05  CARB-REC-TYPE        PIC X(2).
           05  CARB-CARRIER-NO            PIC X(12).
           05  CARB-BROKER-REF            PIC X(16).
           05  CARB-UPDATED-TS            PIC X(26).
           05  CARB-CURRENCY-CODE         PIC X(3).
           05  CARB-REMARKS               PIC X(120).
           05  CARB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CARB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CARB-LINE-COUNT            PIC S9(9) COMP.
           05  CARB-EXPIRY-DATE           PIC 9(8).
           05  CARB-EXPIRY-DATE-R REDEFINES CARB-EXPIRY-DATE.
               10  CARB-YYYY  PIC 9(4).
               10  CARB-MM    PIC 99.
               10  CARB-DD    PIC 99.
           05  CARB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CARB-VESSEL-NAME           PIC X(40).
           05  CARB-COUNTRY-CODE          PIC X(2).
           05  CARB-CONTACT-EMAIL         PIC X(80).
           05  CARB-FILLER          PIC X(36).
