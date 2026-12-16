      * ==================================================================
      * COPYBOOK : PORR06EE - AMER1REINSURANCE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORR06EE.
           05  PORR-REC-TYPE        PIC X(2).
           05  PORR-PORT-NO               PIC X(12).
           05  PORR-REINSURANCE-REF       PIC X(10).
           05  PORR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PORR-CREATED-TS            PIC X(26).
           05  PORR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PORR-LIEN-FLAG             PIC X.
           05  PORR-BROKER-REF            PIC X(14).
           05  PORR-EFFECTIVE-DATE        PIC 9(8).
           05  PORR-EFFECTIVE-DATE-R REDEFINES PORR-EFFECTIVE-DATE.
               10  PORR-YYYY  PIC 9(4).
               10  PORR-MM    PIC 99.
               10  PORR-DD    PIC 99.
           05  PORR-STATUS-CODE           PIC X(3).
           05  PORR-UPDATED-TS            PIC X(26).
           05  PORR-CURRENCY-CODE         PIC X(3).
           05  PORR-SETTLEMENT-DATE       PIC 9(8).
           05  PORR-SETTLEMENT-DATE-R REDEFINES PORR-SETTLEMENT-DATE.
               10  PORR-YYYY  PIC 9(4).
               10  PORR-MM    PIC 99.
               10  PORR-DD    PIC 99.
           05  PORR-FILLER          PIC X(30).
