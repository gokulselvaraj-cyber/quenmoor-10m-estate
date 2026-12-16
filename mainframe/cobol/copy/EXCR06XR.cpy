      * ==================================================================
      * COPYBOOK : EXCR06XR - NORDIC1REINSURANCE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCR06XR.
           05  EXCR-REC-TYPE        PIC X(2).
           05  EXCR-EXCESS-NO             PIC X(12).
           05  EXCR-REINSURANCE-REF       PIC X(10).
           05  EXCR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCR-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCR-PERIL-CODE            PIC X(4).
           05  EXCR-CANCELLED-FLAG        PIC X.
           05  EXCR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCR-SETTLEMENT-DATE       PIC 9(8).
           05  EXCR-SETTLEMENT-DATE-R REDEFINES EXCR-SETTLEMENT-DATE.
               10  EXCR-YYYY  PIC 9(4).
               10  EXCR-MM    PIC 99.
               10  EXCR-DD    PIC 99.
           05  EXCR-FILLER          PIC X(31).
