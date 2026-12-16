      * ==================================================================
      * COPYBOOK : PAYO05VS - APAC1OFFSHORE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYO05VS.
           05  PAYO-REC-TYPE        PIC X(2).
           05  PAYO-PAYMENT-NO            PIC X(12).
           05  PAYO-OFFSHORE-REF          PIC X(16).
           05  PAYO-CURRENCY-CODE         PIC X(3).
           05  PAYO-INSURED-NAME          PIC X(60).
           05  PAYO-TREATY-REF            PIC X(12).
           05  PAYO-UPDATED-TS            PIC X(26).
           05  PAYO-CREATED-BY            PIC X(12).
           05  PAYO-EXPIRY-DATE           PIC 9(8).
           05  PAYO-EXPIRY-DATE-R REDEFINES PAYO-EXPIRY-DATE.
               10  PAYO-YYYY  PIC 9(4).
               10  PAYO-MM    PIC 99.
               10  PAYO-DD    PIC 99.
           05  PAYO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PAYO-LINE-COUNT            PIC S9(9) COMP.
           05  PAYO-FILLER          PIC X(32).
