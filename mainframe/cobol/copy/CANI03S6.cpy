      * ==================================================================
      * COPYBOOK : CANI03S6 - GULF INLAND CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANI03S6.
           05  CANI-REC-TYPE        PIC X(2).
           05  CANI-CANCELLATION-NO       PIC X(12).
           05  CANI-INLAND-REF            PIC X(16).
           05  CANI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CANI-EXPIRY-DATE           PIC 9(8).
           05  CANI-EXPIRY-DATE-R REDEFINES CANI-EXPIRY-DATE.
               10  CANI-YYYY  PIC 9(4).
               10  CANI-MM    PIC 99.
               10  CANI-DD    PIC 99.
           05  CANI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CANI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANI-CREATED-TS            PIC X(26).
           05  CANI-VESSEL-NAME           PIC X(40).
           05  CANI-TREATY-REF            PIC X(12).
           05  CANI-EFFECTIVE-DATE        PIC 9(8).
           05  CANI-EFFECTIVE-DATE-R REDEFINES CANI-EFFECTIVE-DATE.
               10  CANI-YYYY  PIC 9(4).
               10  CANI-MM    PIC 99.
               10  CANI-DD    PIC 99.
           05  CANI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CANI-COUNTRY-CODE          PIC X(2).
           05  CANI-STATUS-CODE           PIC X(3).
           05  CANI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CANI-FILLER          PIC X(22).
