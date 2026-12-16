      * ==================================================================
      * COPYBOOK : CONR00EO - REINSURANCE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONR00EO.
           05  CONR-REC-TYPE        PIC X(2).
           05  CONR-CONDITION-NO          PIC X(12).
           05  CONR-REINSURANCE-REF       PIC X(10).
           05  CONR-PORT-OF-LOADING       PIC X(5).
           05  CONR-CREATED-BY            PIC X(12).
           05  CONR-CANCELLED-FLAG        PIC X.
           05  CONR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONR-LIEN-FLAG             PIC X.
           05  CONR-EFFECTIVE-DATE        PIC 9(8).
           05  CONR-EFFECTIVE-DATE-R REDEFINES CONR-EFFECTIVE-DATE.
               10  CONR-YYYY  PIC 9(4).
               10  CONR-MM    PIC 99.
               10  CONR-DD    PIC 99.
           05  CONR-INSURED-NAME          PIC X(60).
           05  CONR-QUANTITY              PIC S9(9) COMP.
           05  CONR-BROKER-REF            PIC X(14).
           05  CONR-VESSEL-NAME           PIC X(40).
           05  CONR-PORT-OF-DISCHARGE     PIC X(5).
           05  CONR-UPDATED-TS            PIC X(26).
           05  CONR-FILLER          PIC X(16).
