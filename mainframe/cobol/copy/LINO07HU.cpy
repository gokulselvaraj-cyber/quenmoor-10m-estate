      * ==================================================================
      * COPYBOOK : LINO07HU - IBERIA1OFFSHORE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINO07HU.
           05  LINO-REC-TYPE        PIC X(2).
           05  LINO-LINESLIP-NO           PIC X(12).
           05  LINO-OFFSHORE-REF          PIC X(10).
           05  LINO-PERIL-CODE            PIC X(4).
           05  LINO-REMARKS               PIC X(120).
           05  LINO-UPDATED-TS            PIC X(26).
           05  LINO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINO-SETTLEMENT-DATE       PIC 9(8).
           05  LINO-SETTLEMENT-DATE-R REDEFINES LINO-SETTLEMENT-DATE.
               10  LINO-YYYY  PIC 9(4).
               10  LINO-MM    PIC 99.
               10  LINO-DD    PIC 99.
           05  LINO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINO-SURVEYOR-REF          PIC X(12).
           05  LINO-LIEN-FLAG             PIC X.
           05  LINO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINO-COUNTRY-CODE          PIC X(2).
           05  LINO-FILLER          PIC X(34).
