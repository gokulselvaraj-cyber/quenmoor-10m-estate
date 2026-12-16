      * ==================================================================
      * COPYBOOK : EXPS070X - NORDIC1STORAGE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPS070X.
           05  EXPS-REC-TYPE        PIC X(2).
           05  EXPS-EXPOSURE-NO           PIC X(12).
           05  EXPS-STORAGE-REF           PIC X(10).
           05  EXPS-CANCELLED-FLAG        PIC X.
           05  EXPS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXPS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXPS-TREATY-REF            PIC X(12).
           05  EXPS-PORT-OF-LOADING       PIC X(5).
           05  EXPS-CREATED-TS            PIC X(26).
           05  EXPS-SETTLEMENT-DATE       PIC 9(8).
           05  EXPS-SETTLEMENT-DATE-R REDEFINES EXPS-SETTLEMENT-DATE.
               10  EXPS-YYYY  PIC 9(4).
               10  EXPS-MM    PIC 99.
               10  EXPS-DD    PIC 99.
           05  EXPS-FILLER          PIC X(25).
