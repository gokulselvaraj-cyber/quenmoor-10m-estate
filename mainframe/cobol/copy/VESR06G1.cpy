      * ==================================================================
      * COPYBOOK : VESR06G1 - AMER1REINSURANCE VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESR06G1.
           05  VESR-REC-TYPE        PIC X(2).
           05  VESR-VESSEL-NO             PIC X(12).
           05  VESR-REINSURANCE-REF       PIC X(10).
           05  VESR-INSURED-NAME          PIC X(60).
           05  VESR-COUNTRY-CODE          PIC X(2).
           05  VESR-PORT-OF-DISCHARGE     PIC X(5).
           05  VESR-STATUS-CODE           PIC X(3).
           05  VESR-LIEN-FLAG             PIC X.
           05  VESR-REMARKS               PIC X(120).
           05  VESR-SETTLEMENT-DATE       PIC 9(8).
           05  VESR-SETTLEMENT-DATE-R REDEFINES VESR-SETTLEMENT-DATE.
               10  VESR-YYYY  PIC 9(4).
               10  VESR-MM    PIC 99.
               10  VESR-DD    PIC 99.
           05  VESR-FILLER          PIC X(17).
