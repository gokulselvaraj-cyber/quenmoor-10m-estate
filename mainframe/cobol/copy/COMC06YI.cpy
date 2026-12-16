      * ==================================================================
      * COPYBOOK : COMC06YI - NORDIC1CARGO COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMC06YI.
           05  COMC-REC-TYPE        PIC X(2).
           05  COMC-COMMISSION-NO         PIC X(12).
           05  COMC-CARGO-REF             PIC X(12).
           05  COMC-APPROVED-FLAG         PIC X.
           05  COMC-LIEN-FLAG             PIC X.
           05  COMC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COMC-PORT-OF-DISCHARGE     PIC X(5).
           05  COMC-UPDATED-TS            PIC X(26).
           05  COMC-CARGO-CLASS           PIC X(4).
           05  COMC-EXPIRY-DATE           PIC 9(8).
           05  COMC-EXPIRY-DATE-R REDEFINES COMC-EXPIRY-DATE.
               10  COMC-YYYY  PIC 9(4).
               10  COMC-MM    PIC 99.
               10  COMC-DD    PIC 99.
           05  COMC-FILLER          PIC X(34).
