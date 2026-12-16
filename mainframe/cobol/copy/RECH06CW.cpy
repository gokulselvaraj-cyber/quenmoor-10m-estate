      * ==================================================================
      * COPYBOOK : RECH06CW - AMER1HULL RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECH06CW.
           05  RECH-REC-TYPE        PIC X(2).
           05  RECH-RECOVERY-NO           PIC X(12).
           05  RECH-HULL-REF              PIC X(10).
           05  RECH-INSURED-NAME          PIC X(60).
           05  RECH-PERIL-CODE            PIC X(4).
           05  RECH-STATUS-CODE           PIC X(3).
           05  RECH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECH-VESSEL-NAME           PIC X(40).
           05  RECH-CANCELLED-FLAG        PIC X.
           05  RECH-CURRENCY-CODE         PIC X(3).
           05  RECH-EXPIRY-DATE           PIC 9(8).
           05  RECH-EXPIRY-DATE-R REDEFINES RECH-EXPIRY-DATE.
               10  RECH-YYYY  PIC 9(4).
               10  RECH-MM    PIC 99.
               10  RECH-DD    PIC 99.
           05  RECH-QUANTITY              PIC S9(9) COMP.
           05  RECH-APPROVED-FLAG         PIC X.
           05  RECH-FILLER          PIC X(24).
