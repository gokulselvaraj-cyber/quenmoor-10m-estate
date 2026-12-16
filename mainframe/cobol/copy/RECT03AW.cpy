      * ==================================================================
      * COPYBOOK : RECT03AW - IBERIA TRANSIT RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECT03AW.
           05  RECT-REC-TYPE        PIC X(2).
           05  RECT-RECOVERY-NO           PIC X(12).
           05  RECT-TRANSIT-REF           PIC X(12).
           05  RECT-STATUS-CODE           PIC X(3).
           05  RECT-PORT-OF-DISCHARGE     PIC X(5).
           05  RECT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECT-CANCELLED-FLAG        PIC X.
           05  RECT-CREATED-TS            PIC X(26).
           05  RECT-CURRENCY-CODE         PIC X(3).
           05  RECT-LIEN-FLAG             PIC X.
           05  RECT-COUNTRY-CODE          PIC X(2).
           05  RECT-FILLER          PIC X(24).
