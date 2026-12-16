      * ==================================================================
      * COPYBOOK : RETT013W - EMEA TRANSIT RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETT013W.
           05  RETT-REC-TYPE        PIC X(2).
           05  RETT-RETROCESSION-NO       PIC X(12).
           05  RETT-TRANSIT-REF           PIC X(16).
           05  RETT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETT-COUNTRY-CODE          PIC X(2).
           05  RETT-CANCELLED-FLAG        PIC X.
           05  RETT-LIEN-FLAG             PIC X.
           05  RETT-SETTLEMENT-DATE       PIC 9(8).
           05  RETT-SETTLEMENT-DATE-R REDEFINES RETT-SETTLEMENT-DATE.
               10  RETT-YYYY  PIC 9(4).
               10  RETT-MM    PIC 99.
               10  RETT-DD    PIC 99.
           05  RETT-VOYAGE-REF            PIC X(16).
           05  RETT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETT-EFFECTIVE-DATE        PIC 9(8).
           05  RETT-EFFECTIVE-DATE-R REDEFINES RETT-EFFECTIVE-DATE.
               10  RETT-YYYY  PIC 9(4).
               10  RETT-MM    PIC 99.
               10  RETT-DD    PIC 99.
           05  RETT-PORT-OF-LOADING       PIC X(5).
           05  RETT-SURVEYOR-REF          PIC X(12).
           05  RETT-CREATED-TS            PIC X(26).
           05  RETT-FILLER          PIC X(36).
