      * ==================================================================
      * COPYBOOK : RETS072W - NORDIC1STORAGE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETS072W.
           05  RETS-REC-TYPE        PIC X(2).
           05  RETS-RETROCESSION-NO       PIC X(12).
           05  RETS-STORAGE-REF           PIC X(12).
           05  RETS-TREATY-REF            PIC X(12).
           05  RETS-PRIORITY              PIC S9(9) COMP.
           05  RETS-QUANTITY              PIC S9(9) COMP.
           05  RETS-STATUS-CODE           PIC X(3).
           05  RETS-UPDATED-TS            PIC X(26).
           05  RETS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RETS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RETS-SETTLEMENT-DATE       PIC 9(8).
           05  RETS-SETTLEMENT-DATE-R REDEFINES RETS-SETTLEMENT-DATE.
               10  RETS-YYYY  PIC 9(4).
               10  RETS-MM    PIC 99.
               10  RETS-DD    PIC 99.
           05  RETS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RETS-LIEN-FLAG             PIC X.
           05  RETS-CURRENCY-CODE         PIC X(3).
           05  RETS-EXPIRY-DATE           PIC 9(8).
           05  RETS-EXPIRY-DATE-R REDEFINES RETS-EXPIRY-DATE.
               10  RETS-YYYY  PIC 9(4).
               10  RETS-MM    PIC 99.
               10  RETS-DD    PIC 99.
           05  RETS-FILLER          PIC X(24).
