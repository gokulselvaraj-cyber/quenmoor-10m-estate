      * ==================================================================
      * COPYBOOK : CONI00TA - EMEA INLAND CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONI00TA.
           05  CONI-REC-TYPE        PIC X(2).
           05  CONI-CONTAINER-NO          PIC X(12).
           05  CONI-INLAND-REF            PIC X(12).
           05  CONI-LINE-COUNT            PIC S9(9) COMP.
           05  CONI-PERIL-CODE            PIC X(4).
           05  CONI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONI-REMARKS               PIC X(120).
           05  CONI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONI-QUANTITY              PIC S9(9) COMP.
           05  CONI-SETTLEMENT-DATE       PIC 9(8).
           05  CONI-SETTLEMENT-DATE-R REDEFINES CONI-SETTLEMENT-DATE.
               10  CONI-YYYY  PIC 9(4).
               10  CONI-MM    PIC 99.
               10  CONI-DD    PIC 99.
           05  CONI-CANCELLED-FLAG        PIC X.
           05  CONI-CARGO-CLASS           PIC X(4).
           05  CONI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONI-FILLER          PIC X(38).
