      * ==================================================================
      * COPYBOOK : RECT05YZ - APAC1TRANSIT RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECT05YZ.
           05  RECT-REC-TYPE        PIC X(2).
           05  RECT-RECONCILIATION-NO     PIC X(12).
           05  RECT-TRANSIT-REF           PIC X(16).
           05  RECT-CREATED-TS            PIC X(26).
           05  RECT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECT-CURRENCY-CODE         PIC X(3).
           05  RECT-COUNTRY-CODE          PIC X(2).
           05  RECT-LINE-COUNT            PIC S9(9) COMP.
           05  RECT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECT-INSURED-NAME          PIC X(60).
           05  RECT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECT-CANCELLED-FLAG        PIC X.
           05  RECT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECT-PERIL-CODE            PIC X(4).
           05  RECT-FILLER          PIC X(27).
