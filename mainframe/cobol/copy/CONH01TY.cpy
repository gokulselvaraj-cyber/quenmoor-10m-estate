      * ==================================================================
      * COPYBOOK : CONH01TY - AMER HULL CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONH01TY.
           05  CONH-REC-TYPE        PIC X(2).
           05  CONH-CONTAINER-NO          PIC X(12).
           05  CONH-HULL-REF              PIC X(10).
           05  CONH-LIEN-FLAG             PIC X.
           05  CONH-SETTLEMENT-DATE       PIC 9(8).
           05  CONH-SETTLEMENT-DATE-R REDEFINES CONH-SETTLEMENT-DATE.
               10  CONH-YYYY  PIC 9(4).
               10  CONH-MM    PIC 99.
               10  CONH-DD    PIC 99.
           05  CONH-EXPIRY-DATE           PIC 9(8).
           05  CONH-EXPIRY-DATE-R REDEFINES CONH-EXPIRY-DATE.
               10  CONH-YYYY  PIC 9(4).
               10  CONH-MM    PIC 99.
               10  CONH-DD    PIC 99.
           05  CONH-REMARKS               PIC X(120).
           05  CONH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONH-APPROVED-FLAG         PIC X.
           05  CONH-QUANTITY              PIC S9(9) COMP.
           05  CONH-INSURED-NAME          PIC X(60).
           05  CONH-FILLER          PIC X(38).
