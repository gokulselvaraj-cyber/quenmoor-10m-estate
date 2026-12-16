      * ==================================================================
      * COPYBOOK : EXPS034X - IBERIA STORAGE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPS034X.
           05  EXPS-REC-TYPE        PIC X(2).
           05  EXPS-EXPOSURE-NO           PIC X(12).
           05  EXPS-STORAGE-REF           PIC X(12).
           05  EXPS-STATUS-CODE           PIC X(3).
           05  EXPS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXPS-UPDATED-TS            PIC X(26).
           05  EXPS-COUNTRY-CODE          PIC X(2).
           05  EXPS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXPS-VOYAGE-REF            PIC X(16).
           05  EXPS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPS-FILLER          PIC X(25).
