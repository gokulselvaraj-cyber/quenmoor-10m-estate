      * ==================================================================
      * COPYBOOK : RETO006K - OFFSHORE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETO006K.
           05  RETO-REC-TYPE        PIC X(2).
           05  RETO-RETROCESSION-NO       PIC X(12).
           05  RETO-OFFSHORE-REF          PIC X(12).
           05  RETO-LIEN-FLAG             PIC X.
           05  RETO-APPROVED-FLAG         PIC X.
           05  RETO-QUANTITY              PIC S9(9) COMP.
           05  RETO-PRIORITY              PIC S9(9) COMP.
           05  RETO-STATUS-CODE           PIC X(3).
           05  RETO-SETTLEMENT-DATE       PIC 9(8).
           05  RETO-SETTLEMENT-DATE-R REDEFINES RETO-SETTLEMENT-DATE.
               10  RETO-YYYY  PIC 9(4).
               10  RETO-MM    PIC 99.
               10  RETO-DD    PIC 99.
           05  RETO-BROKER-REF            PIC X(14).
           05  RETO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RETO-COUNTRY-CODE          PIC X(2).
           05  RETO-FILLER          PIC X(36).
