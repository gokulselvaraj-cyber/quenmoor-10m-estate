      * ==================================================================
      * COPYBOOK : RETS05YW - APAC1STORAGE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETS05YW.
           05  RETS-REC-TYPE        PIC X(2).
           05  RETS-RETROCESSION-NO       PIC X(12).
           05  RETS-STORAGE-REF           PIC X(16).
           05  RETS-CURRENCY-CODE         PIC X(3).
           05  RETS-PORT-OF-DISCHARGE     PIC X(5).
           05  RETS-QUANTITY              PIC S9(9) COMP.
           05  RETS-EXPIRY-DATE           PIC 9(8).
           05  RETS-EXPIRY-DATE-R REDEFINES RETS-EXPIRY-DATE.
               10  RETS-YYYY  PIC 9(4).
               10  RETS-MM    PIC 99.
               10  RETS-DD    PIC 99.
           05  RETS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RETS-LINE-COUNT            PIC S9(9) COMP.
           05  RETS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RETS-EFFECTIVE-DATE        PIC 9(8).
           05  RETS-EFFECTIVE-DATE-R REDEFINES RETS-EFFECTIVE-DATE.
               10  RETS-YYYY  PIC 9(4).
               10  RETS-MM    PIC 99.
               10  RETS-DD    PIC 99.
           05  RETS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RETS-FILLER          PIC X(24).
