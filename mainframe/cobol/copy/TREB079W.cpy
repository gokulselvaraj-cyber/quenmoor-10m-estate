      * ==================================================================
      * COPYBOOK : TREB079W - IBERIA1BROKER TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREB079W.
           05  TREB-REC-TYPE        PIC X(2).
           05  TREB-TREATY-NO             PIC X(12).
           05  TREB-BROKER-REF            PIC X(10).
           05  TREB-SETTLEMENT-DATE       PIC 9(8).
           05  TREB-SETTLEMENT-DATE-R REDEFINES TREB-SETTLEMENT-DATE.
               10  TREB-YYYY  PIC 9(4).
               10  TREB-MM    PIC 99.
               10  TREB-DD    PIC 99.
           05  TREB-EFFECTIVE-DATE        PIC 9(8).
           05  TREB-EFFECTIVE-DATE-R REDEFINES TREB-EFFECTIVE-DATE.
               10  TREB-YYYY  PIC 9(4).
               10  TREB-MM    PIC 99.
               10  TREB-DD    PIC 99.
           05  TREB-CANCELLED-FLAG        PIC X.
           05  TREB-CREATED-TS            PIC X(26).
           05  TREB-INSURED-NAME          PIC X(60).
           05  TREB-COUNTRY-CODE          PIC X(2).
           05  TREB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TREB-LIEN-FLAG             PIC X.
           05  TREB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TREB-PRIORITY              PIC S9(9) COMP.
           05  TREB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TREB-FILLER          PIC X(36).
