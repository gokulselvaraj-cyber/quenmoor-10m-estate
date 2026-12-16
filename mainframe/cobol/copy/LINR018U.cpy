      * ==================================================================
      * COPYBOOK : LINR018U - APAC REINSURANCE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINR018U.
           05  LINR-REC-TYPE        PIC X(2).
           05  LINR-LINESLIP-NO           PIC X(12).
           05  LINR-REINSURANCE-REF       PIC X(12).
           05  LINR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LINR-SETTLEMENT-DATE       PIC 9(8).
           05  LINR-SETTLEMENT-DATE-R REDEFINES LINR-SETTLEMENT-DATE.
               10  LINR-YYYY  PIC 9(4).
               10  LINR-MM    PIC 99.
               10  LINR-DD    PIC 99.
           05  LINR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINR-PORT-OF-DISCHARGE     PIC X(5).
           05  LINR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINR-PORT-OF-LOADING       PIC X(5).
           05  LINR-UPDATED-TS            PIC X(26).
           05  LINR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINR-PERIL-CODE            PIC X(4).
           05  LINR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LINR-CREATED-TS            PIC X(26).
           05  LINR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LINR-FILLER          PIC X(22).
