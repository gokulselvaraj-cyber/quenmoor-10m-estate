      * ==================================================================
      * COPYBOOK : TREL04CW - BALTIC LIABILITY TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREL04CW.
           05  TREL-REC-TYPE        PIC X(2).
           05  TREL-TREATY-NO             PIC X(12).
           05  TREL-LIABILITY-REF         PIC X(12).
           05  TREL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TREL-VESSEL-NAME           PIC X(40).
           05  TREL-REMARKS               PIC X(120).
           05  TREL-LIEN-FLAG             PIC X.
           05  TREL-CREATED-TS            PIC X(26).
           05  TREL-STATUS-CODE           PIC X(3).
           05  TREL-CARGO-CLASS           PIC X(4).
           05  TREL-PORT-OF-LOADING       PIC X(5).
           05  TREL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TREL-EFFECTIVE-DATE        PIC 9(8).
           05  TREL-EFFECTIVE-DATE-R REDEFINES TREL-EFFECTIVE-DATE.
               10  TREL-YYYY  PIC 9(4).
               10  TREL-MM    PIC 99.
               10  TREL-DD    PIC 99.
           05  TREL-CREATED-BY            PIC X(12).
           05  TREL-FILLER          PIC X(24).
