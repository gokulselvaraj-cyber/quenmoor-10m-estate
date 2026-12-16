      * ==================================================================
      * COPYBOOK : EXPB03D9 - GULF BROKER EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPB03D9.
           05  EXPB-REC-TYPE        PIC X(2).
           05  EXPB-EXPOSURE-NO           PIC X(12).
           05  EXPB-BROKER-REF            PIC X(12).
           05  EXPB-VESSEL-NAME           PIC X(40).
           05  EXPB-EXPIRY-DATE           PIC 9(8).
           05  EXPB-EXPIRY-DATE-R REDEFINES EXPB-EXPIRY-DATE.
               10  EXPB-YYYY  PIC 9(4).
               10  EXPB-MM    PIC 99.
               10  EXPB-DD    PIC 99.
           05  EXPB-CANCELLED-FLAG        PIC X.
           05  EXPB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXPB-COUNTRY-CODE          PIC X(2).
           05  EXPB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPB-PORT-OF-DISCHARGE     PIC X(5).
           05  EXPB-CREATED-BY            PIC X(12).
           05  EXPB-PRIORITY              PIC S9(9) COMP.
           05  EXPB-FILLER          PIC X(37).
