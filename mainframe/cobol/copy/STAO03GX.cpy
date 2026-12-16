      * ==================================================================
      * COPYBOOK : STAO03GX - GULF OFFSHORE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAO03GX.
           05  STAO-REC-TYPE        PIC X(2).
           05  STAO-STATEMENT-NO          PIC X(12).
           05  STAO-OFFSHORE-REF          PIC X(12).
           05  STAO-REMARKS               PIC X(120).
           05  STAO-EFFECTIVE-DATE        PIC 9(8).
           05  STAO-EFFECTIVE-DATE-R REDEFINES STAO-EFFECTIVE-DATE.
               10  STAO-YYYY  PIC 9(4).
               10  STAO-MM    PIC 99.
               10  STAO-DD    PIC 99.
           05  STAO-APPROVED-FLAG         PIC X.
           05  STAO-CANCELLED-FLAG        PIC X.
           05  STAO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  STAO-QUANTITY              PIC S9(9) COMP.
           05  STAO-LIEN-FLAG             PIC X.
           05  STAO-FILLER          PIC X(25).
