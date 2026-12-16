      * ==================================================================
      * COPYBOOK : RECS009Z - STORAGE RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECS009Z.
           05  RECS-REC-TYPE        PIC X(2).
           05  RECS-RECONCILIATION-NO     PIC X(12).
           05  RECS-STORAGE-REF           PIC X(12).
           05  RECS-COUNTRY-CODE          PIC X(2).
           05  RECS-QUANTITY              PIC S9(9) COMP.
           05  RECS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECS-EFFECTIVE-DATE        PIC 9(8).
           05  RECS-EFFECTIVE-DATE-R REDEFINES RECS-EFFECTIVE-DATE.
               10  RECS-YYYY  PIC 9(4).
               10  RECS-MM    PIC 99.
               10  RECS-DD    PIC 99.
           05  RECS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECS-PRIORITY              PIC S9(9) COMP.
           05  RECS-CREATED-TS            PIC X(26).
           05  RECS-CREATED-BY            PIC X(12).
           05  RECS-APPROVED-FLAG         PIC X.
           05  RECS-PORT-OF-LOADING       PIC X(5).
           05  RECS-FILLER          PIC X(39).
