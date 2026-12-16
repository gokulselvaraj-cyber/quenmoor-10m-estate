      * ==================================================================
      * COPYBOOK : CERB04DB - BALTIC BROKER CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERB04DB.
           05  CERB-REC-TYPE        PIC X(2).
           05  CERB-CERTIFICATE-NO        PIC X(12).
           05  CERB-BROKER-REF            PIC X(10).
           05  CERB-COUNTRY-CODE          PIC X(2).
           05  CERB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CERB-VOYAGE-REF            PIC X(16).
           05  CERB-CREATED-TS            PIC X(26).
           05  CERB-INSURED-NAME          PIC X(60).
           05  CERB-SETTLEMENT-DATE       PIC 9(8).
           05  CERB-SETTLEMENT-DATE-R REDEFINES CERB-SETTLEMENT-DATE.
               10  CERB-YYYY  PIC 9(4).
               10  CERB-MM    PIC 99.
               10  CERB-DD    PIC 99.
           05  CERB-TREATY-REF            PIC X(12).
           05  CERB-CANCELLED-FLAG        PIC X.
           05  CERB-SURVEYOR-REF          PIC X(12).
           05  CERB-FILLER          PIC X(39).
