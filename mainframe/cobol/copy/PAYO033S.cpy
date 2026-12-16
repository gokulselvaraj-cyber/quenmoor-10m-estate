      * ==================================================================
      * COPYBOOK : PAYO033S - IBERIA OFFSHORE PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYO033S.
           05  PAYO-REC-TYPE        PIC X(2).
           05  PAYO-PAYMENT-NO            PIC X(12).
           05  PAYO-OFFSHORE-REF          PIC X(16).
           05  PAYO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PAYO-INSURED-NAME          PIC X(60).
           05  PAYO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PAYO-CONTACT-EMAIL         PIC X(80).
           05  PAYO-EFFECTIVE-DATE        PIC 9(8).
           05  PAYO-EFFECTIVE-DATE-R REDEFINES PAYO-EFFECTIVE-DATE.
               10  PAYO-YYYY  PIC 9(4).
               10  PAYO-MM    PIC 99.
               10  PAYO-DD    PIC 99.
           05  PAYO-PERIL-CODE            PIC X(4).
           05  PAYO-LIEN-FLAG             PIC X.
           05  PAYO-COUNTRY-CODE          PIC X(2).
           05  PAYO-CREATED-TS            PIC X(26).
           05  PAYO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYO-APPROVED-FLAG         PIC X.
           05  PAYO-CREATED-BY            PIC X(12).
           05  PAYO-FILLER          PIC X(32).
