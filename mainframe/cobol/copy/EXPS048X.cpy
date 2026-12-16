      * ==================================================================
      * COPYBOOK : EXPS048X - BALTIC STORAGE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPS048X.
           05  EXPS-REC-TYPE        PIC X(2).
           05  EXPS-EXPOSURE-NO           PIC X(12).
           05  EXPS-STORAGE-REF           PIC X(12).
           05  EXPS-TREATY-REF            PIC X(12).
           05  EXPS-VOYAGE-REF            PIC X(16).
           05  EXPS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXPS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPS-EFFECTIVE-DATE        PIC 9(8).
           05  EXPS-EFFECTIVE-DATE-R REDEFINES EXPS-EFFECTIVE-DATE.
               10  EXPS-YYYY  PIC 9(4).
               10  EXPS-MM    PIC 99.
               10  EXPS-DD    PIC 99.
           05  EXPS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPS-PORT-OF-LOADING       PIC X(5).
           05  EXPS-LIEN-FLAG             PIC X.
           05  EXPS-APPROVED-FLAG         PIC X.
           05  EXPS-FILLER          PIC X(25).
