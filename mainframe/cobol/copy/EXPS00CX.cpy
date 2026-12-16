      * ==================================================================
      * COPYBOOK : EXPS00CX - STORAGE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPS00CX.
           05  EXPS-REC-TYPE        PIC X(2).
           05  EXPS-EXPOSURE-NO           PIC X(12).
           05  EXPS-STORAGE-REF           PIC X(10).
           05  EXPS-PORT-OF-LOADING       PIC X(5).
           05  EXPS-VESSEL-NAME           PIC X(40).
           05  EXPS-CONTACT-EMAIL         PIC X(80).
           05  EXPS-PRIORITY              PIC S9(9) COMP.
           05  EXPS-CARGO-CLASS           PIC X(4).
           05  EXPS-EFFECTIVE-DATE        PIC 9(8).
           05  EXPS-EFFECTIVE-DATE-R REDEFINES EXPS-EFFECTIVE-DATE.
               10  EXPS-YYYY  PIC 9(4).
               10  EXPS-MM    PIC 99.
               10  EXPS-DD    PIC 99.
           05  EXPS-COUNTRY-CODE          PIC X(2).
           05  EXPS-INSURED-NAME          PIC X(60).
           05  EXPS-CREATED-BY            PIC X(12).
           05  EXPS-FILLER          PIC X(25).
