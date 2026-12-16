      * ==================================================================
      * COPYBOOK : EXPS020X - AMER STORAGE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPS020X.
           05  EXPS-REC-TYPE        PIC X(2).
           05  EXPS-EXPOSURE-NO           PIC X(12).
           05  EXPS-STORAGE-REF           PIC X(10).
           05  EXPS-BROKER-REF            PIC X(14).
           05  EXPS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXPS-CREATED-TS            PIC X(26).
           05  EXPS-REMARKS               PIC X(120).
           05  EXPS-PORT-OF-DISCHARGE     PIC X(5).
           05  EXPS-CONTACT-EMAIL         PIC X(80).
           05  EXPS-QUANTITY              PIC S9(9) COMP.
           05  EXPS-CURRENCY-CODE         PIC X(3).
           05  EXPS-APPROVED-FLAG         PIC X.
           05  EXPS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXPS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPS-FILLER          PIC X(25).
