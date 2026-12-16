      * ==================================================================
      * COPYBOOK : CANH04SU - LEVANT HULL CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANH04SU.
           05  CANH-REC-TYPE        PIC X(2).
           05  CANH-CANCELLATION-NO       PIC X(12).
           05  CANH-HULL-REF              PIC X(16).
           05  CANH-CANCELLED-FLAG        PIC X.
           05  CANH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANH-VOYAGE-REF            PIC X(16).
           05  CANH-SETTLEMENT-DATE       PIC 9(8).
           05  CANH-SETTLEMENT-DATE-R REDEFINES CANH-SETTLEMENT-DATE.
               10  CANH-YYYY  PIC 9(4).
               10  CANH-MM    PIC 99.
               10  CANH-DD    PIC 99.
           05  CANH-VESSEL-NAME           PIC X(40).
           05  CANH-REMARKS               PIC X(120).
           05  CANH-EFFECTIVE-DATE        PIC 9(8).
           05  CANH-EFFECTIVE-DATE-R REDEFINES CANH-EFFECTIVE-DATE.
               10  CANH-YYYY  PIC 9(4).
               10  CANH-MM    PIC 99.
               10  CANH-DD    PIC 99.
           05  CANH-BROKER-REF            PIC X(14).
           05  CANH-CREATED-BY            PIC X(12).
           05  CANH-CREATED-TS            PIC X(26).
           05  CANH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CANH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CANH-FILLER          PIC X(22).
