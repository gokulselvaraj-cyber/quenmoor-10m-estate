      * ==================================================================
      * COPYBOOK : RETB02B8 - NORDIC BROKER RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETB02B8.
           05  RETB-REC-TYPE        PIC X(2).
           05  RETB-RETROCESSION-NO       PIC X(12).
           05  RETB-BROKER-REF            PIC X(10).
           05  RETB-CREATED-BY            PIC X(12).
           05  RETB-REMARKS               PIC X(120).
           05  RETB-PERIL-CODE            PIC X(4).
           05  RETB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RETB-COUNTRY-CODE          PIC X(2).
           05  RETB-CURRENCY-CODE         PIC X(3).
           05  RETB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RETB-SETTLEMENT-DATE       PIC 9(8).
           05  RETB-SETTLEMENT-DATE-R REDEFINES RETB-SETTLEMENT-DATE.
               10  RETB-YYYY  PIC 9(4).
               10  RETB-MM    PIC 99.
               10  RETB-DD    PIC 99.
           05  RETB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RETB-CREATED-TS            PIC X(26).
           05  RETB-FILLER          PIC X(36).
