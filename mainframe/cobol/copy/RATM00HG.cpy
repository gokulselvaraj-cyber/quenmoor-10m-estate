      * ==================================================================
      * COPYBOOK : RATM00HG - MARINE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATM00HG.
           05  RATM-REC-TYPE        PIC X(2).
           05  RATM-RATE-NO               PIC X(12).
           05  RATM-MARINE-REF            PIC X(12).
           05  RATM-EXPIRY-DATE           PIC 9(8).
           05  RATM-EXPIRY-DATE-R REDEFINES RATM-EXPIRY-DATE.
               10  RATM-YYYY  PIC 9(4).
               10  RATM-MM    PIC 99.
               10  RATM-DD    PIC 99.
           05  RATM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RATM-CURRENCY-CODE         PIC X(3).
           05  RATM-UPDATED-TS            PIC X(26).
           05  RATM-APPROVED-FLAG         PIC X.
           05  RATM-TREATY-REF            PIC X(12).
           05  RATM-SURVEYOR-REF          PIC X(12).
           05  RATM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATM-BROKER-REF            PIC X(14).
           05  RATM-FILLER          PIC X(20).
