      * ==================================================================
      * COPYBOOK : CANH05CU - EMEA1HULL CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANH05CU.
           05  CANH-REC-TYPE        PIC X(2).
           05  CANH-CANCELLATION-NO       PIC X(12).
           05  CANH-HULL-REF              PIC X(12).
           05  CANH-CURRENCY-CODE         PIC X(3).
           05  CANH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANH-BROKER-REF            PIC X(14).
           05  CANH-PERIL-CODE            PIC X(4).
           05  CANH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CANH-EXPIRY-DATE           PIC 9(8).
           05  CANH-EXPIRY-DATE-R REDEFINES CANH-EXPIRY-DATE.
               10  CANH-YYYY  PIC 9(4).
               10  CANH-MM    PIC 99.
               10  CANH-DD    PIC 99.
           05  CANH-SURVEYOR-REF          PIC X(12).
           05  CANH-UPDATED-TS            PIC X(26).
           05  CANH-CREATED-TS            PIC X(26).
           05  CANH-FILLER          PIC X(22).
