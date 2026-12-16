      * ==================================================================
      * COPYBOOK : COMS04D6 - BALTIC STORAGE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMS04D6.
           05  COMS-REC-TYPE        PIC X(2).
           05  COMS-COMMISSION-NO         PIC X(12).
           05  COMS-STORAGE-REF           PIC X(16).
           05  COMS-SETTLEMENT-DATE       PIC 9(8).
           05  COMS-SETTLEMENT-DATE-R REDEFINES COMS-SETTLEMENT-DATE.
               10  COMS-YYYY  PIC 9(4).
               10  COMS-MM    PIC 99.
               10  COMS-DD    PIC 99.
           05  COMS-REMARKS               PIC X(120).
           05  COMS-BROKER-REF            PIC X(14).
           05  COMS-CURRENCY-CODE         PIC X(3).
           05  COMS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COMS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMS-UPDATED-TS            PIC X(26).
           05  COMS-TREATY-REF            PIC X(12).
           05  COMS-EXPIRY-DATE           PIC 9(8).
           05  COMS-EXPIRY-DATE-R REDEFINES COMS-EXPIRY-DATE.
               10  COMS-YYYY  PIC 9(4).
               10  COMS-MM    PIC 99.
               10  COMS-DD    PIC 99.
           05  COMS-FILLER          PIC X(34).
