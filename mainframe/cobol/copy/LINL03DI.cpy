      * ==================================================================
      * COPYBOOK : LINL03DI - GULF LIABILITY LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINL03DI.
           05  LINL-REC-TYPE        PIC X(2).
           05  LINL-LINESLIP-NO           PIC X(12).
           05  LINL-LIABILITY-REF         PIC X(16).
           05  LINL-SURVEYOR-REF          PIC X(12).
           05  LINL-QUANTITY              PIC S9(9) COMP.
           05  LINL-EFFECTIVE-DATE        PIC 9(8).
           05  LINL-EFFECTIVE-DATE-R REDEFINES LINL-EFFECTIVE-DATE.
               10  LINL-YYYY  PIC 9(4).
               10  LINL-MM    PIC 99.
               10  LINL-DD    PIC 99.
           05  LINL-CREATED-TS            PIC X(26).
           05  LINL-LIEN-FLAG             PIC X.
           05  LINL-EXPIRY-DATE           PIC 9(8).
           05  LINL-EXPIRY-DATE-R REDEFINES LINL-EXPIRY-DATE.
               10  LINL-YYYY  PIC 9(4).
               10  LINL-MM    PIC 99.
               10  LINL-DD    PIC 99.
           05  LINL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LINL-UPDATED-TS            PIC X(26).
           05  LINL-REMARKS               PIC X(120).
           05  LINL-INSURED-NAME          PIC X(60).
           05  LINL-FILLER          PIC X(22).
