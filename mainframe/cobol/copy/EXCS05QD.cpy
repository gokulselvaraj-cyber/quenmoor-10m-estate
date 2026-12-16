      * ==================================================================
      * COPYBOOK : EXCS05QD - APAC1STORAGE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCS05QD.
           05  EXCS-REC-TYPE        PIC X(2).
           05  EXCS-EXCLUSION-NO          PIC X(12).
           05  EXCS-STORAGE-REF           PIC X(16).
           05  EXCS-QUANTITY              PIC S9(9) COMP.
           05  EXCS-EXPIRY-DATE           PIC 9(8).
           05  EXCS-EXPIRY-DATE-R REDEFINES EXCS-EXPIRY-DATE.
               10  EXCS-YYYY  PIC 9(4).
               10  EXCS-MM    PIC 99.
               10  EXCS-DD    PIC 99.
           05  EXCS-VOYAGE-REF            PIC X(16).
           05  EXCS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCS-UPDATED-TS            PIC X(26).
           05  EXCS-CREATED-TS            PIC X(26).
           05  EXCS-PERIL-CODE            PIC X(4).
           05  EXCS-PRIORITY              PIC S9(9) COMP.
           05  EXCS-TREATY-REF            PIC X(12).
           05  EXCS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCS-SETTLEMENT-DATE       PIC 9(8).
           05  EXCS-SETTLEMENT-DATE-R REDEFINES EXCS-SETTLEMENT-DATE.
               10  EXCS-YYYY  PIC 9(4).
               10  EXCS-MM    PIC 99.
               10  EXCS-DD    PIC 99.
           05  EXCS-FILLER          PIC X(29).
