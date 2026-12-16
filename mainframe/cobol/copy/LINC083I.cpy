      * ==================================================================
      * COPYBOOK : LINC083I - GULF1CARGO LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINC083I.
           05  LINC-REC-TYPE        PIC X(2).
           05  LINC-LINESLIP-NO           PIC X(12).
           05  LINC-CARGO-REF             PIC X(10).
           05  LINC-LIEN-FLAG             PIC X.
           05  LINC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LINC-EXPIRY-DATE           PIC 9(8).
           05  LINC-EXPIRY-DATE-R REDEFINES LINC-EXPIRY-DATE.
               10  LINC-YYYY  PIC 9(4).
               10  LINC-MM    PIC 99.
               10  LINC-DD    PIC 99.
           05  LINC-EFFECTIVE-DATE        PIC 9(8).
           05  LINC-EFFECTIVE-DATE-R REDEFINES LINC-EFFECTIVE-DATE.
               10  LINC-YYYY  PIC 9(4).
               10  LINC-MM    PIC 99.
               10  LINC-DD    PIC 99.
           05  LINC-STATUS-CODE           PIC X(3).
           05  LINC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINC-CREATED-BY            PIC X(12).
           05  LINC-PORT-OF-LOADING       PIC X(5).
           05  LINC-REMARKS               PIC X(120).
           05  LINC-FILLER          PIC X(22).
