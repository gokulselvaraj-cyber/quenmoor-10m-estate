      * ==================================================================
      * COPYBOOK : HOLH040B - BALTIC HULL HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLH040B.
           05  HOLH-REC-TYPE        PIC X(2).
           05  HOLH-HOLD-NO               PIC X(12).
           05  HOLH-HULL-REF              PIC X(10).
           05  HOLH-LINE-COUNT            PIC S9(9) COMP.
           05  HOLH-VOYAGE-REF            PIC X(16).
           05  HOLH-EXPIRY-DATE           PIC 9(8).
           05  HOLH-EXPIRY-DATE-R REDEFINES HOLH-EXPIRY-DATE.
               10  HOLH-YYYY  PIC 9(4).
               10  HOLH-MM    PIC 99.
               10  HOLH-DD    PIC 99.
           05  HOLH-CARGO-CLASS           PIC X(4).
           05  HOLH-EFFECTIVE-DATE        PIC 9(8).
           05  HOLH-EFFECTIVE-DATE-R REDEFINES HOLH-EFFECTIVE-DATE.
               10  HOLH-YYYY  PIC 9(4).
               10  HOLH-MM    PIC 99.
               10  HOLH-DD    PIC 99.
           05  HOLH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLH-PRIORITY              PIC S9(9) COMP.
           05  HOLH-CREATED-BY            PIC X(12).
           05  HOLH-STATUS-CODE           PIC X(3).
           05  HOLH-FILLER          PIC X(27).
