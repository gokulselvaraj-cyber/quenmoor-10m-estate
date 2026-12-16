      * ==================================================================
      * COPYBOOK : CONS00AY - STORAGE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONS00AY.
           05  CONS-REC-TYPE        PIC X(2).
           05  CONS-CONTAINER-NO          PIC X(12).
           05  CONS-STORAGE-REF           PIC X(10).
           05  CONS-EXPIRY-DATE           PIC 9(8).
           05  CONS-EXPIRY-DATE-R REDEFINES CONS-EXPIRY-DATE.
               10  CONS-YYYY  PIC 9(4).
               10  CONS-MM    PIC 99.
               10  CONS-DD    PIC 99.
           05  CONS-CREATED-BY            PIC X(12).
           05  CONS-APPROVED-FLAG         PIC X.
           05  CONS-VESSEL-NAME           PIC X(40).
           05  CONS-PERIL-CODE            PIC X(4).
           05  CONS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONS-REMARKS               PIC X(120).
           05  CONS-TREATY-REF            PIC X(12).
           05  CONS-FILLER          PIC X(26).
