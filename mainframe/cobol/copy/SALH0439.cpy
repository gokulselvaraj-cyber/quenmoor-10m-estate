      * ==================================================================
      * COPYBOOK : SALH0439 - BALTIC HULL SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALH0439.
           05  SALH-REC-TYPE        PIC X(2).
           05  SALH-SALVAGE-NO            PIC X(12).
           05  SALH-HULL-REF              PIC X(12).
           05  SALH-STATUS-CODE           PIC X(3).
           05  SALH-TREATY-REF            PIC X(12).
           05  SALH-REMARKS               PIC X(120).
           05  SALH-CANCELLED-FLAG        PIC X.
           05  SALH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SALH-EXPIRY-DATE           PIC 9(8).
           05  SALH-EXPIRY-DATE-R REDEFINES SALH-EXPIRY-DATE.
               10  SALH-YYYY  PIC 9(4).
               10  SALH-MM    PIC 99.
               10  SALH-DD    PIC 99.
           05  SALH-CREATED-TS            PIC X(26).
           05  SALH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SALH-FILLER          PIC X(37).
