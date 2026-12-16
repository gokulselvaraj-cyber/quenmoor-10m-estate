      * ==================================================================
      * COPYBOOK : RETS01IW - APAC STORAGE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETS01IW.
           05  RETS-REC-TYPE        PIC X(2).
           05  RETS-RETROCESSION-NO       PIC X(12).
           05  RETS-STORAGE-REF           PIC X(10).
           05  RETS-REMARKS               PIC X(120).
           05  RETS-PORT-OF-LOADING       PIC X(5).
           05  RETS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RETS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RETS-EXPIRY-DATE           PIC 9(8).
           05  RETS-EXPIRY-DATE-R REDEFINES RETS-EXPIRY-DATE.
               10  RETS-YYYY  PIC 9(4).
               10  RETS-MM    PIC 99.
               10  RETS-DD    PIC 99.
           05  RETS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RETS-VESSEL-NAME           PIC X(40).
           05  RETS-LINE-COUNT            PIC S9(9) COMP.
           05  RETS-PORT-OF-DISCHARGE     PIC X(5).
           05  RETS-CURRENCY-CODE         PIC X(3).
           05  RETS-CANCELLED-FLAG        PIC X.
           05  RETS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RETS-FILLER          PIC X(24).
