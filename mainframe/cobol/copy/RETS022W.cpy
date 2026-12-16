      * ==================================================================
      * COPYBOOK : RETS022W - AMER STORAGE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETS022W.
           05  RETS-REC-TYPE        PIC X(2).
           05  RETS-RETROCESSION-NO       PIC X(12).
           05  RETS-STORAGE-REF           PIC X(10).
           05  RETS-BROKER-REF            PIC X(14).
           05  RETS-EXPIRY-DATE           PIC 9(8).
           05  RETS-EXPIRY-DATE-R REDEFINES RETS-EXPIRY-DATE.
               10  RETS-YYYY  PIC 9(4).
               10  RETS-MM    PIC 99.
               10  RETS-DD    PIC 99.
           05  RETS-CURRENCY-CODE         PIC X(3).
           05  RETS-COUNTRY-CODE          PIC X(2).
           05  RETS-PORT-OF-LOADING       PIC X(5).
           05  RETS-CREATED-BY            PIC X(12).
           05  RETS-TREATY-REF            PIC X(12).
           05  RETS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RETS-PERIL-CODE            PIC X(4).
           05  RETS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RETS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RETS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RETS-FILLER          PIC X(24).
