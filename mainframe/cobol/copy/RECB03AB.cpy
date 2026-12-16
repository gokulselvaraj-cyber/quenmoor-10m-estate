      * ==================================================================
      * COPYBOOK : RECB03AB - IBERIA BROKER RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECB03AB.
           05  RECB-REC-TYPE        PIC X(2).
           05  RECB-RECONCILIATION-NO     PIC X(12).
           05  RECB-BROKER-REF            PIC X(16).
           05  RECB-CANCELLED-FLAG        PIC X.
           05  RECB-CURRENCY-CODE         PIC X(3).
           05  RECB-EXPIRY-DATE           PIC 9(8).
           05  RECB-EXPIRY-DATE-R REDEFINES RECB-EXPIRY-DATE.
               10  RECB-YYYY  PIC 9(4).
               10  RECB-MM    PIC 99.
               10  RECB-DD    PIC 99.
           05  RECB-COUNTRY-CODE          PIC X(2).
           05  RECB-CREATED-TS            PIC X(26).
           05  RECB-CREATED-BY            PIC X(12).
           05  RECB-QUANTITY              PIC S9(9) COMP.
           05  RECB-FILLER          PIC X(27).
