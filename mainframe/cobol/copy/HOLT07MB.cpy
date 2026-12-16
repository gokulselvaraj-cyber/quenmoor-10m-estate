      * ==================================================================
      * COPYBOOK : HOLT07MB - IBERIA1TRANSIT HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLT07MB.
           05  HOLT-REC-TYPE        PIC X(2).
           05  HOLT-HOLD-NO               PIC X(12).
           05  HOLT-TRANSIT-REF           PIC X(16).
           05  HOLT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  HOLT-TREATY-REF            PIC X(12).
           05  HOLT-CREATED-TS            PIC X(26).
           05  HOLT-LINE-COUNT            PIC S9(9) COMP.
           05  HOLT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  HOLT-CANCELLED-FLAG        PIC X.
           05  HOLT-EFFECTIVE-DATE        PIC 9(8).
           05  HOLT-EFFECTIVE-DATE-R REDEFINES HOLT-EFFECTIVE-DATE.
               10  HOLT-YYYY  PIC 9(4).
               10  HOLT-MM    PIC 99.
               10  HOLT-DD    PIC 99.
           05  HOLT-QUANTITY              PIC S9(9) COMP.
           05  HOLT-FILLER          PIC X(27).
