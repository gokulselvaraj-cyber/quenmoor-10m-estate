      * ==================================================================
      * COPYBOOK : RECT07QW - IBERIA1TRANSIT RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECT07QW.
           05  RECT-REC-TYPE        PIC X(2).
           05  RECT-RECOVERY-NO           PIC X(12).
           05  RECT-TRANSIT-REF           PIC X(12).
           05  RECT-PERIL-CODE            PIC X(4).
           05  RECT-CREATED-TS            PIC X(26).
           05  RECT-STATUS-CODE           PIC X(3).
           05  RECT-INSURED-NAME          PIC X(60).
           05  RECT-EXPIRY-DATE           PIC 9(8).
           05  RECT-EXPIRY-DATE-R REDEFINES RECT-EXPIRY-DATE.
               10  RECT-YYYY  PIC 9(4).
               10  RECT-MM    PIC 99.
               10  RECT-DD    PIC 99.
           05  RECT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECT-PRIORITY              PIC S9(9) COMP.
           05  RECT-SURVEYOR-REF          PIC X(12).
           05  RECT-EFFECTIVE-DATE        PIC 9(8).
           05  RECT-EFFECTIVE-DATE-R REDEFINES RECT-EFFECTIVE-DATE.
               10  RECT-YYYY  PIC 9(4).
               10  RECT-MM    PIC 99.
               10  RECT-DD    PIC 99.
           05  RECT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECT-FILLER          PIC X(24).
