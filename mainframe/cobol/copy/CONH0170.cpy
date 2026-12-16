      * ==================================================================
      * COPYBOOK : CONH0170 - APAC HULL CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONH0170.
           05  CONH-REC-TYPE        PIC X(2).
           05  CONH-CONDITION-NO          PIC X(12).
           05  CONH-HULL-REF              PIC X(16).
           05  CONH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONH-CARGO-CLASS           PIC X(4).
           05  CONH-EXPIRY-DATE           PIC 9(8).
           05  CONH-EXPIRY-DATE-R REDEFINES CONH-EXPIRY-DATE.
               10  CONH-YYYY  PIC 9(4).
               10  CONH-MM    PIC 99.
               10  CONH-DD    PIC 99.
           05  CONH-CREATED-TS            PIC X(26).
           05  CONH-APPROVED-FLAG         PIC X.
           05  CONH-QUANTITY              PIC S9(9) COMP.
           05  CONH-LINE-COUNT            PIC S9(9) COMP.
           05  CONH-LIEN-FLAG             PIC X.
           05  CONH-PRIORITY              PIC S9(9) COMP.
           05  CONH-BROKER-REF            PIC X(14).
           05  CONH-FILLER          PIC X(28).
