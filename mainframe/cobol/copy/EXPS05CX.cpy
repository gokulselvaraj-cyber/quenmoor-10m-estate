      * ==================================================================
      * COPYBOOK : EXPS05CX - EMEA1STORAGE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPS05CX.
           05  EXPS-REC-TYPE        PIC X(2).
           05  EXPS-EXPOSURE-NO           PIC X(12).
           05  EXPS-STORAGE-REF           PIC X(12).
           05  EXPS-SETTLEMENT-DATE       PIC 9(8).
           05  EXPS-SETTLEMENT-DATE-R REDEFINES EXPS-SETTLEMENT-DATE.
               10  EXPS-YYYY  PIC 9(4).
               10  EXPS-MM    PIC 99.
               10  EXPS-DD    PIC 99.
           05  EXPS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXPS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXPS-PERIL-CODE            PIC X(4).
           05  EXPS-CREATED-TS            PIC X(26).
           05  EXPS-COUNTRY-CODE          PIC X(2).
           05  EXPS-LIEN-FLAG             PIC X.
           05  EXPS-STATUS-CODE           PIC X(3).
           05  EXPS-PORT-OF-LOADING       PIC X(5).
           05  EXPS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPS-SURVEYOR-REF          PIC X(12).
           05  EXPS-FILLER          PIC X(25).
