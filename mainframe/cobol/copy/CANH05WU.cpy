      * ==================================================================
      * COPYBOOK : CANH05WU - APAC1HULL CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANH05WU.
           05  CANH-REC-TYPE        PIC X(2).
           05  CANH-CANCELLATION-NO       PIC X(12).
           05  CANH-HULL-REF              PIC X(12).
           05  CANH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANH-PERIL-CODE            PIC X(4).
           05  CANH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANH-VOYAGE-REF            PIC X(16).
           05  CANH-SURVEYOR-REF          PIC X(12).
           05  CANH-SETTLEMENT-DATE       PIC 9(8).
           05  CANH-SETTLEMENT-DATE-R REDEFINES CANH-SETTLEMENT-DATE.
               10  CANH-YYYY  PIC 9(4).
               10  CANH-MM    PIC 99.
               10  CANH-DD    PIC 99.
           05  CANH-STATUS-CODE           PIC X(3).
           05  CANH-FILLER          PIC X(22).
