      * ==================================================================
      * COPYBOOK : MANP032B - IBERIA PROJECT MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANP032B.
           05  MANP-REC-TYPE        PIC X(2).
           05  MANP-MANIFEST-NO           PIC X(12).
           05  MANP-PROJECT-REF           PIC X(10).
           05  MANP-PRIORITY              PIC S9(9) COMP.
           05  MANP-EXPIRY-DATE           PIC 9(8).
           05  MANP-EXPIRY-DATE-R REDEFINES MANP-EXPIRY-DATE.
               10  MANP-YYYY  PIC 9(4).
               10  MANP-MM    PIC 99.
               10  MANP-DD    PIC 99.
           05  MANP-LINE-COUNT            PIC S9(9) COMP.
           05  MANP-CREATED-TS            PIC X(26).
           05  MANP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  MANP-REMARKS               PIC X(120).
           05  MANP-EFFECTIVE-DATE        PIC 9(8).
           05  MANP-EFFECTIVE-DATE-R REDEFINES MANP-EFFECTIVE-DATE.
               10  MANP-YYYY  PIC 9(4).
               10  MANP-MM    PIC 99.
               10  MANP-DD    PIC 99.
           05  MANP-CURRENCY-CODE         PIC X(3).
           05  MANP-QUANTITY              PIC S9(9) COMP.
           05  MANP-FILLER          PIC X(27).
