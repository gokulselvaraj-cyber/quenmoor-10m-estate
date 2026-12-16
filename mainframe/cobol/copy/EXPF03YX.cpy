      * ==================================================================
      * COPYBOOK : EXPF03YX - BALTIC FLEET EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPF03YX.
           05  EXPF-REC-TYPE        PIC X(2).
           05  EXPF-EXPOSURE-NO           PIC X(12).
           05  EXPF-FLEET-REF             PIC X(12).
           05  EXPF-VOYAGE-REF            PIC X(16).
           05  EXPF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXPF-CANCELLED-FLAG        PIC X.
           05  EXPF-VESSEL-NAME           PIC X(40).
           05  EXPF-LINE-COUNT            PIC S9(9) COMP.
           05  EXPF-EFFECTIVE-DATE        PIC 9(8).
           05  EXPF-EFFECTIVE-DATE-R REDEFINES EXPF-EFFECTIVE-DATE.
               10  EXPF-YYYY  PIC 9(4).
               10  EXPF-MM    PIC 99.
               10  EXPF-DD    PIC 99.
           05  EXPF-UPDATED-TS            PIC X(26).
           05  EXPF-LIEN-FLAG             PIC X.
           05  EXPF-REMARKS               PIC X(120).
           05  EXPF-COUNTRY-CODE          PIC X(2).
           05  EXPF-FILLER          PIC X(25).
