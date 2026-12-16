      * ==================================================================
      * COPYBOOK : ACCM043Y - BALTIC MARINE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCM043Y.
           05  ACCM-REC-TYPE        PIC X(2).
           05  ACCM-ACCUMULATION-NO       PIC X(12).
           05  ACCM-MARINE-REF            PIC X(10).
           05  ACCM-INSURED-NAME          PIC X(60).
           05  ACCM-EFFECTIVE-DATE        PIC 9(8).
           05  ACCM-EFFECTIVE-DATE-R REDEFINES ACCM-EFFECTIVE-DATE.
               10  ACCM-YYYY  PIC 9(4).
               10  ACCM-MM    PIC 99.
               10  ACCM-DD    PIC 99.
           05  ACCM-PORT-OF-DISCHARGE     PIC X(5).
           05  ACCM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ACCM-CREATED-BY            PIC X(12).
           05  ACCM-CREATED-TS            PIC X(26).
           05  ACCM-LIEN-FLAG             PIC X.
           05  ACCM-PERIL-CODE            PIC X(4).
           05  ACCM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ACCM-FILLER          PIC X(38).
