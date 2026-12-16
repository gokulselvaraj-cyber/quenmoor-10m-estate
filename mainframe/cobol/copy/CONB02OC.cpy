      * ==================================================================
      * COPYBOOK : CONB02OC - NORDIC BROKER CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONB02OC.
           05  CONB-REC-TYPE        PIC X(2).
           05  CONB-CONDITION-NO          PIC X(12).
           05  CONB-BROKER-REF            PIC X(10).
           05  CONB-CREATED-TS            PIC X(26).
           05  CONB-VESSEL-NAME           PIC X(40).
           05  CONB-VOYAGE-REF            PIC X(16).
           05  CONB-COUNTRY-CODE          PIC X(2).
           05  CONB-QUANTITY              PIC S9(9) COMP.
           05  CONB-EXPIRY-DATE           PIC 9(8).
           05  CONB-EXPIRY-DATE-R REDEFINES CONB-EXPIRY-DATE.
               10  CONB-YYYY  PIC 9(4).
               10  CONB-MM    PIC 99.
               10  CONB-DD    PIC 99.
           05  CONB-PRIORITY              PIC S9(9) COMP.
           05  CONB-APPROVED-FLAG         PIC X.
           05  CONB-SURVEYOR-REF          PIC X(12).
           05  CONB-CURRENCY-CODE         PIC X(3).
           05  CONB-FILLER          PIC X(28).
