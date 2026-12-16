      * ==================================================================
      * COPYBOOK : SALP071X - NORDIC1PROJECT SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALP071X.
           05  SALP-REC-TYPE        PIC X(2).
           05  SALP-SALVAGE-NO            PIC X(12).
           05  SALP-PROJECT-REF           PIC X(12).
           05  SALP-UPDATED-TS            PIC X(26).
           05  SALP-REMARKS               PIC X(120).
           05  SALP-VOYAGE-REF            PIC X(16).
           05  SALP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SALP-SETTLEMENT-DATE       PIC 9(8).
           05  SALP-SETTLEMENT-DATE-R REDEFINES SALP-SETTLEMENT-DATE.
               10  SALP-YYYY  PIC 9(4).
               10  SALP-MM    PIC 99.
               10  SALP-DD    PIC 99.
           05  SALP-CURRENCY-CODE         PIC X(3).
           05  SALP-CREATED-TS            PIC X(26).
           05  SALP-COUNTRY-CODE          PIC X(2).
           05  SALP-CREATED-BY            PIC X(12).
           05  SALP-BROKER-REF            PIC X(14).
           05  SALP-TREATY-REF            PIC X(12).
           05  SALP-APPROVED-FLAG         PIC X.
           05  SALP-FILLER          PIC X(37).
