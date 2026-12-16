      * ==================================================================
      * COPYBOOK : PAYO03NS - GULF OFFSHORE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYO03NS.
           05  PAYO-REC-TYPE        PIC X(2).
           05  PAYO-PAYMENT-NO            PIC X(12).
           05  PAYO-OFFSHORE-REF          PIC X(16).
           05  PAYO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PAYO-REMARKS               PIC X(120).
           05  PAYO-EFFECTIVE-DATE        PIC 9(8).
           05  PAYO-EFFECTIVE-DATE-R REDEFINES PAYO-EFFECTIVE-DATE.
               10  PAYO-YYYY  PIC 9(4).
               10  PAYO-MM    PIC 99.
               10  PAYO-DD    PIC 99.
           05  PAYO-TREATY-REF            PIC X(12).
           05  PAYO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PAYO-CONTACT-EMAIL         PIC X(80).
           05  PAYO-LIEN-FLAG             PIC X.
           05  PAYO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PAYO-SETTLEMENT-DATE       PIC 9(8).
           05  PAYO-SETTLEMENT-DATE-R REDEFINES PAYO-SETTLEMENT-DATE.
               10  PAYO-YYYY  PIC 9(4).
               10  PAYO-MM    PIC 99.
               10  PAYO-DD    PIC 99.
           05  PAYO-STATUS-CODE           PIC X(3).
           05  PAYO-UPDATED-TS            PIC X(26).
           05  PAYO-CURRENCY-CODE         PIC X(3).
           05  PAYO-FILLER          PIC X(32).
