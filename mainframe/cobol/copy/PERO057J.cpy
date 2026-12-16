      * ==================================================================
      * COPYBOOK : PERO057J - EMEA1OFFSHORE PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERO057J.
           05  PERO-REC-TYPE        PIC X(2).
           05  PERO-PERIL-NO              PIC X(12).
           05  PERO-OFFSHORE-REF          PIC X(12).
           05  PERO-SETTLEMENT-DATE       PIC 9(8).
           05  PERO-SETTLEMENT-DATE-R REDEFINES PERO-SETTLEMENT-DATE.
               10  PERO-YYYY  PIC 9(4).
               10  PERO-MM    PIC 99.
               10  PERO-DD    PIC 99.
           05  PERO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERO-QUANTITY              PIC S9(9) COMP.
           05  PERO-UPDATED-TS            PIC X(26).
           05  PERO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PERO-INSURED-NAME          PIC X(60).
           05  PERO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PERO-EFFECTIVE-DATE        PIC 9(8).
           05  PERO-EFFECTIVE-DATE-R REDEFINES PERO-EFFECTIVE-DATE.
               10  PERO-YYYY  PIC 9(4).
               10  PERO-MM    PIC 99.
               10  PERO-DD    PIC 99.
           05  PERO-STATUS-CODE           PIC X(3).
           05  PERO-PORT-OF-DISCHARGE     PIC X(5).
           05  PERO-EXPIRY-DATE           PIC 9(8).
           05  PERO-EXPIRY-DATE-R REDEFINES PERO-EXPIRY-DATE.
               10  PERO-YYYY  PIC 9(4).
               10  PERO-MM    PIC 99.
               10  PERO-DD    PIC 99.
           05  PERO-FILLER          PIC X(23).
