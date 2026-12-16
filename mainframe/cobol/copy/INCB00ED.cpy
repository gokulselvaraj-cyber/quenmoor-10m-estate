      * ==================================================================
      * COPYBOOK : INCB00ED - BROKER INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCB00ED.
           05  INCB-REC-TYPE        PIC X(2).
           05  INCB-INCIDENT-NO           PIC X(12).
           05  INCB-BROKER-REF            PIC X(10).
           05  INCB-CREATED-TS            PIC X(26).
           05  INCB-EXPIRY-DATE           PIC 9(8).
           05  INCB-EXPIRY-DATE-R REDEFINES INCB-EXPIRY-DATE.
               10  INCB-YYYY  PIC 9(4).
               10  INCB-MM    PIC 99.
               10  INCB-DD    PIC 99.
           05  INCB-EFFECTIVE-DATE        PIC 9(8).
           05  INCB-EFFECTIVE-DATE-R REDEFINES INCB-EFFECTIVE-DATE.
               10  INCB-YYYY  PIC 9(4).
               10  INCB-MM    PIC 99.
               10  INCB-DD    PIC 99.
           05  INCB-CURRENCY-CODE         PIC X(3).
           05  INCB-STATUS-CODE           PIC X(3).
           05  INCB-SETTLEMENT-DATE       PIC 9(8).
           05  INCB-SETTLEMENT-DATE-R REDEFINES INCB-SETTLEMENT-DATE.
               10  INCB-YYYY  PIC 9(4).
               10  INCB-MM    PIC 99.
               10  INCB-DD    PIC 99.
           05  INCB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCB-COUNTRY-CODE          PIC X(2).
           05  INCB-FILLER          PIC X(29).
