      * ==================================================================
      * COPYBOOK : CERH00NZ - EMEA HULL CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERH00NZ.
           05  CERH-REC-TYPE        PIC X(2).
           05  CERH-CERTIFICATE-NO        PIC X(12).
           05  CERH-HULL-REF              PIC X(12).
           05  CERH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CERH-SURVEYOR-REF          PIC X(12).
           05  CERH-BROKER-REF            PIC X(14).
           05  CERH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CERH-SETTLEMENT-DATE       PIC 9(8).
           05  CERH-SETTLEMENT-DATE-R REDEFINES CERH-SETTLEMENT-DATE.
               10  CERH-YYYY  PIC 9(4).
               10  CERH-MM    PIC 99.
               10  CERH-DD    PIC 99.
           05  CERH-STATUS-CODE           PIC X(3).
           05  CERH-COUNTRY-CODE          PIC X(2).
           05  CERH-PORT-OF-DISCHARGE     PIC X(5).
           05  CERH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CERH-EXPIRY-DATE           PIC 9(8).
           05  CERH-EXPIRY-DATE-R REDEFINES CERH-EXPIRY-DATE.
               10  CERH-YYYY  PIC 9(4).
               10  CERH-MM    PIC 99.
               10  CERH-DD    PIC 99.
           05  CERH-FILLER          PIC X(39).
