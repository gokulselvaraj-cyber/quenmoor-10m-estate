      * ==================================================================
      * COPYBOOK : INSR03JS - GULF REINSURANCE INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSR03JS.
           05  INSR-REC-TYPE        PIC X(2).
           05  INSR-INSTALMENT-NO         PIC X(12).
           05  INSR-REINSURANCE-REF       PIC X(12).
           05  INSR-APPROVED-FLAG         PIC X.
           05  INSR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSR-CURRENCY-CODE         PIC X(3).
           05  INSR-LIEN-FLAG             PIC X.
           05  INSR-CREATED-BY            PIC X(12).
           05  INSR-BROKER-REF            PIC X(14).
           05  INSR-QUANTITY              PIC S9(9) COMP.
           05  INSR-EFFECTIVE-DATE        PIC 9(8).
           05  INSR-EFFECTIVE-DATE-R REDEFINES INSR-EFFECTIVE-DATE.
               10  INSR-YYYY  PIC 9(4).
               10  INSR-MM    PIC 99.
               10  INSR-DD    PIC 99.
           05  INSR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSR-TREATY-REF            PIC X(12).
           05  INSR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSR-FILLER          PIC X(32).
