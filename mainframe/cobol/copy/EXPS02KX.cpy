      * ==================================================================
      * COPYBOOK : EXPS02KX - NORDIC STORAGE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPS02KX.
           05  EXPS-REC-TYPE        PIC X(2).
           05  EXPS-EXPOSURE-NO           PIC X(12).
           05  EXPS-STORAGE-REF           PIC X(16).
           05  EXPS-EFFECTIVE-DATE        PIC 9(8).
           05  EXPS-EFFECTIVE-DATE-R REDEFINES EXPS-EFFECTIVE-DATE.
               10  EXPS-YYYY  PIC 9(4).
               10  EXPS-MM    PIC 99.
               10  EXPS-DD    PIC 99.
           05  EXPS-CARGO-CLASS           PIC X(4).
           05  EXPS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPS-UPDATED-TS            PIC X(26).
           05  EXPS-CREATED-BY            PIC X(12).
           05  EXPS-VESSEL-NAME           PIC X(40).
           05  EXPS-COUNTRY-CODE          PIC X(2).
           05  EXPS-STATUS-CODE           PIC X(3).
           05  EXPS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXPS-CONTACT-EMAIL         PIC X(80).
           05  EXPS-PORT-OF-LOADING       PIC X(5).
           05  EXPS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXPS-FILLER          PIC X(25).
