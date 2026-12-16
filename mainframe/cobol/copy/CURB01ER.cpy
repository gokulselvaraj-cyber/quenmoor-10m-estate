      * ==================================================================
      * COPYBOOK : CURB01ER - APAC BROKER CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURB01ER.
           05  CURB-REC-TYPE        PIC X(2).
           05  CURB-CURRENCY-NO           PIC X(12).
           05  CURB-BROKER-REF            PIC X(16).
           05  CURB-COUNTRY-CODE          PIC X(2).
           05  CURB-CANCELLED-FLAG        PIC X.
           05  CURB-EXPIRY-DATE           PIC 9(8).
           05  CURB-EXPIRY-DATE-R REDEFINES CURB-EXPIRY-DATE.
               10  CURB-YYYY  PIC 9(4).
               10  CURB-MM    PIC 99.
               10  CURB-DD    PIC 99.
           05  CURB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CURB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURB-VOYAGE-REF            PIC X(16).
           05  CURB-VESSEL-NAME           PIC X(40).
           05  CURB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CURB-SETTLEMENT-DATE       PIC 9(8).
           05  CURB-SETTLEMENT-DATE-R REDEFINES CURB-SETTLEMENT-DATE.
               10  CURB-YYYY  PIC 9(4).
               10  CURB-MM    PIC 99.
               10  CURB-DD    PIC 99.
           05  CURB-TREATY-REF            PIC X(12).
           05  CURB-FILLER          PIC X(19).
