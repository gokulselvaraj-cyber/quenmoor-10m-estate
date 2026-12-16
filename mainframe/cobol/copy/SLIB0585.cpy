      * ==================================================================
      * COPYBOOK : SLIB0585 - EMEA1BROKER SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIB0585.
           05  SLIB-REC-TYPE        PIC X(2).
           05  SLIB-SLIP-NO               PIC X(12).
           05  SLIB-BROKER-REF            PIC X(12).
           05  SLIB-COUNTRY-CODE          PIC X(2).
           05  SLIB-STATUS-CODE           PIC X(3).
           05  SLIB-SETTLEMENT-DATE       PIC 9(8).
           05  SLIB-SETTLEMENT-DATE-R REDEFINES SLIB-SETTLEMENT-DATE.
               10  SLIB-YYYY  PIC 9(4).
               10  SLIB-MM    PIC 99.
               10  SLIB-DD    PIC 99.
           05  SLIB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SLIB-CREATED-TS            PIC X(26).
           05  SLIB-PORT-OF-LOADING       PIC X(5).
           05  SLIB-CANCELLED-FLAG        PIC X.
           05  SLIB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SLIB-VESSEL-NAME           PIC X(40).
           05  SLIB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SLIB-FILLER          PIC X(21).
