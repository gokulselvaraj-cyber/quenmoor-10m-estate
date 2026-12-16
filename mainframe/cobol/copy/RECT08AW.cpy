      * ==================================================================
      * COPYBOOK : RECT08AW - GULF1TRANSIT RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECT08AW.
           05  RECT-REC-TYPE        PIC X(2).
           05  RECT-RECOVERY-NO           PIC X(12).
           05  RECT-TRANSIT-REF           PIC X(10).
           05  RECT-PORT-OF-DISCHARGE     PIC X(5).
           05  RECT-TREATY-REF            PIC X(12).
           05  RECT-EXPIRY-DATE           PIC 9(8).
           05  RECT-EXPIRY-DATE-R REDEFINES RECT-EXPIRY-DATE.
               10  RECT-YYYY  PIC 9(4).
               10  RECT-MM    PIC 99.
               10  RECT-DD    PIC 99.
           05  RECT-STATUS-CODE           PIC X(3).
           05  RECT-INSURED-NAME          PIC X(60).
           05  RECT-REMARKS               PIC X(120).
           05  RECT-CANCELLED-FLAG        PIC X.
           05  RECT-SURVEYOR-REF          PIC X(12).
           05  RECT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECT-COUNTRY-CODE          PIC X(2).
           05  RECT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECT-FILLER          PIC X(24).
