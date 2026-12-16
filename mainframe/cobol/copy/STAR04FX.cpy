      * ==================================================================
      * COPYBOOK : STAR04FX - BALTIC REINSURANCE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAR04FX.
           05  STAR-REC-TYPE        PIC X(2).
           05  STAR-STATEMENT-NO          PIC X(12).
           05  STAR-REINSURANCE-REF       PIC X(16).
           05  STAR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAR-CANCELLED-FLAG        PIC X.
           05  STAR-REMARKS               PIC X(120).
           05  STAR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  STAR-EFFECTIVE-DATE        PIC 9(8).
           05  STAR-EFFECTIVE-DATE-R REDEFINES STAR-EFFECTIVE-DATE.
               10  STAR-YYYY  PIC 9(4).
               10  STAR-MM    PIC 99.
               10  STAR-DD    PIC 99.
           05  STAR-PORT-OF-LOADING       PIC X(5).
           05  STAR-TREATY-REF            PIC X(12).
           05  STAR-FILLER          PIC X(37).
