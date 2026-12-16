      * ==================================================================
      * COPYBOOK : ALLS083M - GULF1STORAGE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLS083M.
           05  ALLS-REC-TYPE        PIC X(2).
           05  ALLS-ALLOCATION-NO         PIC X(12).
           05  ALLS-STORAGE-REF           PIC X(16).
           05  ALLS-REMARKS               PIC X(120).
           05  ALLS-CURRENCY-CODE         PIC X(3).
           05  ALLS-EXPIRY-DATE           PIC 9(8).
           05  ALLS-EXPIRY-DATE-R REDEFINES ALLS-EXPIRY-DATE.
               10  ALLS-YYYY  PIC 9(4).
               10  ALLS-MM    PIC 99.
               10  ALLS-DD    PIC 99.
           05  ALLS-CANCELLED-FLAG        PIC X.
           05  ALLS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ALLS-APPROVED-FLAG         PIC X.
           05  ALLS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ALLS-PORT-OF-LOADING       PIC X(5).
           05  ALLS-TREATY-REF            PIC X(12).
           05  ALLS-CREATED-TS            PIC X(26).
           05  ALLS-BROKER-REF            PIC X(14).
           05  ALLS-INSURED-NAME          PIC X(60).
           05  ALLS-FILLER          PIC X(26).
