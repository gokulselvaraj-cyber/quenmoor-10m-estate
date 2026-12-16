      * ==================================================================
      * COPYBOOK : EXPS06GX - AMER1STORAGE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPS06GX.
           05  EXPS-REC-TYPE        PIC X(2).
           05  EXPS-EXPOSURE-NO           PIC X(12).
           05  EXPS-STORAGE-REF           PIC X(12).
           05  EXPS-LIEN-FLAG             PIC X.
           05  EXPS-STATUS-CODE           PIC X(3).
           05  EXPS-COUNTRY-CODE          PIC X(2).
           05  EXPS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPS-APPROVED-FLAG         PIC X.
           05  EXPS-VESSEL-NAME           PIC X(40).
           05  EXPS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXPS-CANCELLED-FLAG        PIC X.
           05  EXPS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXPS-PORT-OF-LOADING       PIC X(5).
           05  EXPS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXPS-FILLER          PIC X(25).
