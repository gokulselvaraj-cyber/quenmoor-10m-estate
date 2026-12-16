      * ==================================================================
      * COPYBOOK : COMR003U - REINSURANCE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMR003U.
           05  COMR-REC-TYPE        PIC X(2).
           05  COMR-COMMISSION-NO         PIC X(12).
           05  COMR-REINSURANCE-REF       PIC X(10).
           05  COMR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COMR-CREATED-BY            PIC X(12).
           05  COMR-SETTLEMENT-DATE       PIC 9(8).
           05  COMR-SETTLEMENT-DATE-R REDEFINES COMR-SETTLEMENT-DATE.
               10  COMR-YYYY  PIC 9(4).
               10  COMR-MM    PIC 99.
               10  COMR-DD    PIC 99.
           05  COMR-CREATED-TS            PIC X(26).
           05  COMR-PORT-OF-LOADING       PIC X(5).
           05  COMR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COMR-PERIL-CODE            PIC X(4).
           05  COMR-TREATY-REF            PIC X(12).
           05  COMR-CURRENCY-CODE         PIC X(3).
           05  COMR-SURVEYOR-REF          PIC X(12).
           05  COMR-FILLER          PIC X(34).
