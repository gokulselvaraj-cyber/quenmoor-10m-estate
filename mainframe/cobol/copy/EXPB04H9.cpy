      * ==================================================================
      * COPYBOOK : EXPB04H9 - LEVANT BROKER EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPB04H9.
           05  EXPB-REC-TYPE        PIC X(2).
           05  EXPB-EXPOSURE-NO           PIC X(12).
           05  EXPB-BROKER-REF            PIC X(16).
           05  EXPB-LIEN-FLAG             PIC X.
           05  EXPB-STATUS-CODE           PIC X(3).
           05  EXPB-PORT-OF-LOADING       PIC X(5).
           05  EXPB-INSURED-NAME          PIC X(60).
           05  EXPB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXPB-VOYAGE-REF            PIC X(16).
           05  EXPB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPB-PRIORITY              PIC S9(9) COMP.
           05  EXPB-SETTLEMENT-DATE       PIC 9(8).
           05  EXPB-SETTLEMENT-DATE-R REDEFINES EXPB-SETTLEMENT-DATE.
               10  EXPB-YYYY  PIC 9(4).
               10  EXPB-MM    PIC 99.
               10  EXPB-DD    PIC 99.
           05  EXPB-EFFECTIVE-DATE        PIC 9(8).
           05  EXPB-EFFECTIVE-DATE-R REDEFINES EXPB-EFFECTIVE-DATE.
               10  EXPB-YYYY  PIC 9(4).
               10  EXPB-MM    PIC 99.
               10  EXPB-DD    PIC 99.
           05  EXPB-PERIL-CODE            PIC X(4).
           05  EXPB-UPDATED-TS            PIC X(26).
           05  EXPB-FILLER          PIC X(37).
