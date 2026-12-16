      * ==================================================================
      * COPYBOOK : PAYO04RS - LEVANT OFFSHORE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYO04RS.
           05  PAYO-REC-TYPE        PIC X(2).
           05  PAYO-PAYMENT-NO            PIC X(12).
           05  PAYO-OFFSHORE-REF          PIC X(16).
           05  PAYO-PORT-OF-LOADING       PIC X(5).
           05  PAYO-CURRENCY-CODE         PIC X(3).
           05  PAYO-VESSEL-NAME           PIC X(40).
           05  PAYO-SETTLEMENT-DATE       PIC 9(8).
           05  PAYO-SETTLEMENT-DATE-R REDEFINES PAYO-SETTLEMENT-DATE.
               10  PAYO-YYYY  PIC 9(4).
               10  PAYO-MM    PIC 99.
               10  PAYO-DD    PIC 99.
           05  PAYO-APPROVED-FLAG         PIC X.
           05  PAYO-PERIL-CODE            PIC X(4).
           05  PAYO-LINE-COUNT            PIC S9(9) COMP.
           05  PAYO-CANCELLED-FLAG        PIC X.
           05  PAYO-CREATED-TS            PIC X(26).
           05  PAYO-INSURED-NAME          PIC X(60).
           05  PAYO-SURVEYOR-REF          PIC X(12).
           05  PAYO-FILLER          PIC X(32).
