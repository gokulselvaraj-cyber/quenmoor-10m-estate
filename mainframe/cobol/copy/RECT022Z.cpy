      * ==================================================================
      * COPYBOOK : RECT022Z - AMER TRANSIT RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECT022Z.
           05  RECT-REC-TYPE        PIC X(2).
           05  RECT-RECONCILIATION-NO     PIC X(12).
           05  RECT-TRANSIT-REF           PIC X(10).
           05  RECT-VESSEL-NAME           PIC X(40).
           05  RECT-CREATED-TS            PIC X(26).
           05  RECT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECT-CURRENCY-CODE         PIC X(3).
           05  RECT-CANCELLED-FLAG        PIC X.
           05  RECT-TREATY-REF            PIC X(12).
           05  RECT-CREATED-BY            PIC X(12).
           05  RECT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECT-LIEN-FLAG             PIC X.
           05  RECT-EXPIRY-DATE           PIC 9(8).
           05  RECT-EXPIRY-DATE-R REDEFINES RECT-EXPIRY-DATE.
               10  RECT-YYYY  PIC 9(4).
               10  RECT-MM    PIC 99.
               10  RECT-DD    PIC 99.
           05  RECT-FILLER          PIC X(27).
