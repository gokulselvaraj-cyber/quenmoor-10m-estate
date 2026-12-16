      * ==================================================================
      * COPYBOOK : VESR02K1 - NORDIC REINSURANCE VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESR02K1.
           05  VESR-REC-TYPE        PIC X(2).
           05  VESR-VESSEL-NO             PIC X(12).
           05  VESR-REINSURANCE-REF       PIC X(16).
           05  VESR-EFFECTIVE-DATE        PIC 9(8).
           05  VESR-EFFECTIVE-DATE-R REDEFINES VESR-EFFECTIVE-DATE.
               10  VESR-YYYY  PIC 9(4).
               10  VESR-MM    PIC 99.
               10  VESR-DD    PIC 99.
           05  VESR-BROKER-REF            PIC X(14).
           05  VESR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VESR-UPDATED-TS            PIC X(26).
           05  VESR-VOYAGE-REF            PIC X(16).
           05  VESR-COUNTRY-CODE          PIC X(2).
           05  VESR-INSURED-NAME          PIC X(60).
           05  VESR-LIEN-FLAG             PIC X.
           05  VESR-FILLER          PIC X(17).
