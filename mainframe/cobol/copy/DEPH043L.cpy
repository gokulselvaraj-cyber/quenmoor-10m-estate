      * ==================================================================
      * COPYBOOK : DEPH043L - BALTIC HULL DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPH043L.
           05  DEPH-REC-TYPE        PIC X(2).
           05  DEPH-DEPOT-NO              PIC X(12).
           05  DEPH-HULL-REF              PIC X(10).
           05  DEPH-APPROVED-FLAG         PIC X.
           05  DEPH-CREATED-TS            PIC X(26).
           05  DEPH-UPDATED-TS            PIC X(26).
           05  DEPH-BROKER-REF            PIC X(14).
           05  DEPH-TREATY-REF            PIC X(12).
           05  DEPH-CURRENCY-CODE         PIC X(3).
           05  DEPH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEPH-LINE-COUNT            PIC S9(9) COMP.
           05  DEPH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEPH-COUNTRY-CODE          PIC X(2).
           05  DEPH-FILLER          PIC X(25).
