      * ==================================================================
      * COPYBOOK : EXCL05TP - APAC1LIABILITY EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCL05TP.
           05  EXCL-REC-TYPE        PIC X(2).
           05  EXCL-EXCLUSION-NO          PIC X(12).
           05  EXCL-LIABILITY-REF         PIC X(12).
           05  EXCL-BROKER-REF            PIC X(14).
           05  EXCL-EXPIRY-DATE           PIC 9(8).
           05  EXCL-EXPIRY-DATE-R REDEFINES EXCL-EXPIRY-DATE.
               10  EXCL-YYYY  PIC 9(4).
               10  EXCL-MM    PIC 99.
               10  EXCL-DD    PIC 99.
           05  EXCL-CREATED-BY            PIC X(12).
           05  EXCL-PORT-OF-LOADING       PIC X(5).
           05  EXCL-APPROVED-FLAG         PIC X.
           05  EXCL-STATUS-CODE           PIC X(3).
           05  EXCL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCL-CANCELLED-FLAG        PIC X.
           05  EXCL-FILLER          PIC X(29).
