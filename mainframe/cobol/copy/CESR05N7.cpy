      * ==================================================================
      * COPYBOOK : CESR05N7 - APAC1REINSURANCE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESR05N7.
           05  CESR-REC-TYPE        PIC X(2).
           05  CESR-CESSION-NO            PIC X(12).
           05  CESR-REINSURANCE-REF       PIC X(16).
           05  CESR-PORT-OF-DISCHARGE     PIC X(5).
           05  CESR-CURRENCY-CODE         PIC X(3).
           05  CESR-SETTLEMENT-DATE       PIC 9(8).
           05  CESR-SETTLEMENT-DATE-R REDEFINES CESR-SETTLEMENT-DATE.
               10  CESR-YYYY  PIC 9(4).
               10  CESR-MM    PIC 99.
               10  CESR-DD    PIC 99.
           05  CESR-COUNTRY-CODE          PIC X(2).
           05  CESR-STATUS-CODE           PIC X(3).
           05  CESR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESR-PRIORITY              PIC S9(9) COMP.
           05  CESR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESR-BROKER-REF            PIC X(14).
           05  CESR-EFFECTIVE-DATE        PIC 9(8).
           05  CESR-EFFECTIVE-DATE-R REDEFINES CESR-EFFECTIVE-DATE.
               10  CESR-YYYY  PIC 9(4).
               10  CESR-MM    PIC 99.
               10  CESR-DD    PIC 99.
           05  CESR-CREATED-BY            PIC X(12).
           05  CESR-FILLER          PIC X(35).
