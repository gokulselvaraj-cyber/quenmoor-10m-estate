      * ==================================================================
      * COPYBOOK : EXCS0033 - STORAGE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCS0033.
           05  EXCS-REC-TYPE        PIC X(2).
           05  EXCS-EXCESS-NO             PIC X(12).
           05  EXCS-STORAGE-REF           PIC X(16).
           05  EXCS-LINE-COUNT            PIC S9(9) COMP.
           05  EXCS-CREATED-BY            PIC X(12).
           05  EXCS-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCS-INSURED-NAME          PIC X(60).
           05  EXCS-SETTLEMENT-DATE       PIC 9(8).
           05  EXCS-SETTLEMENT-DATE-R REDEFINES EXCS-SETTLEMENT-DATE.
               10  EXCS-YYYY  PIC 9(4).
               10  EXCS-MM    PIC 99.
               10  EXCS-DD    PIC 99.
           05  EXCS-BROKER-REF            PIC X(14).
           05  EXCS-TREATY-REF            PIC X(12).
           05  EXCS-CURRENCY-CODE         PIC X(3).
           05  EXCS-FILLER          PIC X(31).
