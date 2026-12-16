      * ==================================================================
      * COPYBOOK : RETO01UK - AMER OFFSHORE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETO01UK.
           05  RETO-REC-TYPE        PIC X(2).
           05  RETO-RETROCESSION-NO       PIC X(12).
           05  RETO-OFFSHORE-REF          PIC X(16).
           05  RETO-VOYAGE-REF            PIC X(16).
           05  RETO-CONTACT-EMAIL         PIC X(80).
           05  RETO-VESSEL-NAME           PIC X(40).
           05  RETO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RETO-STATUS-CODE           PIC X(3).
           05  RETO-CURRENCY-CODE         PIC X(3).
           05  RETO-SETTLEMENT-DATE       PIC 9(8).
           05  RETO-SETTLEMENT-DATE-R REDEFINES RETO-SETTLEMENT-DATE.
               10  RETO-YYYY  PIC 9(4).
               10  RETO-MM    PIC 99.
               10  RETO-DD    PIC 99.
           05  RETO-FILLER          PIC X(36).
