      * ==================================================================
      * COPYBOOK : CESP03A7 - IBERIA PROJECT CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESP03A7.
           05  CESP-REC-TYPE        PIC X(2).
           05  CESP-CESSION-NO            PIC X(12).
           05  CESP-PROJECT-REF           PIC X(16).
           05  CESP-PORT-OF-DISCHARGE     PIC X(5).
           05  CESP-LIEN-FLAG             PIC X.
           05  CESP-QUANTITY              PIC S9(9) COMP.
           05  CESP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CESP-EXPIRY-DATE           PIC 9(8).
           05  CESP-EXPIRY-DATE-R REDEFINES CESP-EXPIRY-DATE.
               10  CESP-YYYY  PIC 9(4).
               10  CESP-MM    PIC 99.
               10  CESP-DD    PIC 99.
           05  CESP-INSURED-NAME          PIC X(60).
           05  CESP-CANCELLED-FLAG        PIC X.
           05  CESP-FILLER          PIC X(23).
