      * ==================================================================
      * COPYBOOK : MANR05ZB - APAC1REINSURANCE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANR05ZB.
           05  MANR-REC-TYPE        PIC X(2).
           05  MANR-MANIFEST-NO           PIC X(12).
           05  MANR-REINSURANCE-REF       PIC X(10).
           05  MANR-EFFECTIVE-DATE        PIC 9(8).
           05  MANR-EFFECTIVE-DATE-R REDEFINES MANR-EFFECTIVE-DATE.
               10  MANR-YYYY  PIC 9(4).
               10  MANR-MM    PIC 99.
               10  MANR-DD    PIC 99.
           05  MANR-COUNTRY-CODE          PIC X(2).
           05  MANR-APPROVED-FLAG         PIC X.
           05  MANR-CURRENCY-CODE         PIC X(3).
           05  MANR-PORT-OF-DISCHARGE     PIC X(5).
           05  MANR-STATUS-CODE           PIC X(3).
           05  MANR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  MANR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  MANR-LIEN-FLAG             PIC X.
           05  MANR-SETTLEMENT-DATE       PIC 9(8).
           05  MANR-SETTLEMENT-DATE-R REDEFINES MANR-SETTLEMENT-DATE.
               10  MANR-YYYY  PIC 9(4).
               10  MANR-MM    PIC 99.
               10  MANR-DD    PIC 99.
           05  MANR-BROKER-REF            PIC X(14).
           05  MANR-FILLER          PIC X(39).
