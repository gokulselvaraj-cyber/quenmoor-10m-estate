      * ==================================================================
      * COPYBOOK : PREO06YH - NORDIC1OFFSHORE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREO06YH.
           05  PREO-REC-TYPE        PIC X(2).
           05  PREO-PREMIUM-NO            PIC X(12).
           05  PREO-OFFSHORE-REF          PIC X(16).
           05  PREO-PORT-OF-LOADING       PIC X(5).
           05  PREO-CANCELLED-FLAG        PIC X.
           05  PREO-CREATED-TS            PIC X(26).
           05  PREO-SETTLEMENT-DATE       PIC 9(8).
           05  PREO-SETTLEMENT-DATE-R REDEFINES PREO-SETTLEMENT-DATE.
               10  PREO-YYYY  PIC 9(4).
               10  PREO-MM    PIC 99.
               10  PREO-DD    PIC 99.
           05  PREO-CONTACT-EMAIL         PIC X(80).
           05  PREO-INSURED-NAME          PIC X(60).
           05  PREO-VESSEL-NAME           PIC X(40).
           05  PREO-FILLER          PIC X(33).
