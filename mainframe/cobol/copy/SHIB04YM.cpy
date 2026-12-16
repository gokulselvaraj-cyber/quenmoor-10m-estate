      * ==================================================================
      * COPYBOOK : SHIB04YM - LEVANT BROKER SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIB04YM.
           05  SHIB-REC-TYPE        PIC X(2).
           05  SHIB-SHIPMENT-NO           PIC X(12).
           05  SHIB-BROKER-REF            PIC X(16).
           05  SHIB-EFFECTIVE-DATE        PIC 9(8).
           05  SHIB-EFFECTIVE-DATE-R REDEFINES SHIB-EFFECTIVE-DATE.
               10  SHIB-YYYY  PIC 9(4).
               10  SHIB-MM    PIC 99.
               10  SHIB-DD    PIC 99.
           05  SHIB-PRIORITY              PIC S9(9) COMP.
           05  SHIB-SETTLEMENT-DATE       PIC 9(8).
           05  SHIB-SETTLEMENT-DATE-R REDEFINES SHIB-SETTLEMENT-DATE.
               10  SHIB-YYYY  PIC 9(4).
               10  SHIB-MM    PIC 99.
               10  SHIB-DD    PIC 99.
           05  SHIB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SHIB-COUNTRY-CODE          PIC X(2).
           05  SHIB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SHIB-INSURED-NAME          PIC X(60).
           05  SHIB-LINE-COUNT            PIC S9(9) COMP.
           05  SHIB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHIB-FILLER          PIC X(38).
