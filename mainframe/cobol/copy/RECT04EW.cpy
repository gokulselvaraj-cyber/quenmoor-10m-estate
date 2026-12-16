      * ==================================================================
      * COPYBOOK : RECT04EW - BALTIC TRANSIT RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECT04EW.
           05  RECT-REC-TYPE        PIC X(2).
           05  RECT-RECOVERY-NO           PIC X(12).
           05  RECT-TRANSIT-REF           PIC X(10).
           05  RECT-STATUS-CODE           PIC X(3).
           05  RECT-UPDATED-TS            PIC X(26).
           05  RECT-APPROVED-FLAG         PIC X.
           05  RECT-EFFECTIVE-DATE        PIC 9(8).
           05  RECT-EFFECTIVE-DATE-R REDEFINES RECT-EFFECTIVE-DATE.
               10  RECT-YYYY  PIC 9(4).
               10  RECT-MM    PIC 99.
               10  RECT-DD    PIC 99.
           05  RECT-CREATED-BY            PIC X(12).
           05  RECT-QUANTITY              PIC S9(9) COMP.
           05  RECT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECT-PORT-OF-LOADING       PIC X(5).
           05  RECT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECT-FILLER          PIC X(24).
