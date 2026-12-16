      * ==================================================================
      * COPYBOOK : EXPS01GX - APAC STORAGE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPS01GX.
           05  EXPS-REC-TYPE        PIC X(2).
           05  EXPS-EXPOSURE-NO           PIC X(12).
           05  EXPS-STORAGE-REF           PIC X(12).
           05  EXPS-QUANTITY              PIC S9(9) COMP.
           05  EXPS-PORT-OF-DISCHARGE     PIC X(5).
           05  EXPS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPS-PRIORITY              PIC S9(9) COMP.
           05  EXPS-CREATED-BY            PIC X(12).
           05  EXPS-STATUS-CODE           PIC X(3).
           05  EXPS-COUNTRY-CODE          PIC X(2).
           05  EXPS-FILLER          PIC X(25).
